#include "game.h"
#include "sound.h"
#include <algorithm>
#include <fstream>
#include <random>

Game::Game() : state(GameState::Menu), current_level(1), current_enemy(nullptr) {}

void Game::new_game() {
    player = std::make_unique<Player>();
    current_level = 1;
    dungeon = std::make_unique<Dungeon>(16, 16, current_level);
    dungeon->generate();
    state = GameState::Exploring;
    log_message = "欢迎来到地下城！使用 WASD 或方向键移动，Enter 进入出口。";
}

void Game::next_level() {
    current_level++;
    if (current_level > 5) {
        state = GameState::Victory;
        log_message = "恭喜通关！你征服了整座地下城！";
        play_sound_victory();
        return;
    }
    dungeon = std::make_unique<Dungeon>(16, 16, current_level);
    dungeon->generate();
    player->x = dungeon->player_x;
    player->y = dungeon->player_y;
    state = GameState::Exploring;
    log_message = "进入第 " + std::to_string(current_level) + " 层！";
}

void Game::move_player(int dx, int dy) {
    if (state != GameState::Exploring) return;
    if (!dungeon->move_player(dx, dy)) {
        log_message = "撞墙了！";
        return;
    }
    player->x = dungeon->player_x;
    player->y = dungeon->player_y;

    Enemy* e = dungeon->get_enemy_at(player->x, player->y);
    if (e) {
        current_enemy = e;
        state = GameState::Combat;
        log_message = "战斗开始！你遭遇了 " + e->name + "。";
        return;
    }

    MapObject* item = dungeon->get_item_at(player->x, player->y);
    if (item && item->active) {
        if (item->symbol == '+') {
            player->potions++;
            dungeon->remove_item(item->x, item->y);
            log_message = "拾取了治疗药水！";
            play_sound_item();
        } else if (item->symbol == '?') {
            player->attack += 1;
            player->max_hp += 5;
            player->hp += 5;
            dungeon->remove_item(item->x, item->y);
            log_message = "打开宝箱！攻击力和生命值得到了提升！";
            play_sound_item();
        }
    }

    if (dungeon->tiles[player->y][player->x] == TileType::Exit) {
        log_message = "你发现了出口！按 Enter 进入下一层。";
    } else {
        log_message = "移动中...";
    }

    // 敌人回合：随机移动
    dungeon->update_enemies();

    // 骷髅弓箭手远程射击（同一行或列，射程内）
    std::string ranged_log;
    bool played_damage_sound = false;
    for (auto& e : dungeon->enemies) {
        if (!e->is_alive || !e->ranged || !player) continue;
        int dist_x = std::abs(player->x - e->x);
        int dist_y = std::abs(player->y - e->y);
        if ((dist_x == 0 || dist_y == 0) && (dist_x + dist_y) <= e->range && (dist_x + dist_y) > 0) {
            player->take_damage(e->attack);
            if (!played_damage_sound) {
                play_sound_damage();
                played_damage_sound = true;
            }
            if (!ranged_log.empty()) ranged_log += " ";
            ranged_log += e->name + " 射出一箭，造成 " + std::to_string(e->attack) + " 点伤害！";
            if (!player->is_alive) {
                state = GameState::GameOver;
                log_message = "你被 " + e->name + " 射杀了...";
                play_sound_gameover();
                return;
            }
        }
    }
    if (!ranged_log.empty()) {
        log_message = ranged_log;
    }

    // 敌人追上玩家？
    Enemy* approaching = dungeon->get_enemy_at(player->x, player->y);
    if (approaching) {
        current_enemy = approaching;
        state = GameState::Combat;
        log_message = approaching->name + " 追上了你，战斗开始！";
    }
}

void Game::interact() {
    if (state == GameState::Exploring) {
        if (dungeon->tiles[player->y][player->x] == TileType::Exit) {
            int alive_enemies = 0;
            for (const auto& e : dungeon->enemies) {
                if (e->is_alive) ++alive_enemies;
            }
            if (alive_enemies > 0) {
                log_message = "⚠ 出口被魔力封锁了！还有 " + std::to_string(alive_enemies) + " 个敌人未被消灭。";
                return;
            }
            next_level();
        }
    }
}

void Game::tick_cooldowns() {
    if (!player) return;
    if (player->skill_cd_heavy > 0) --player->skill_cd_heavy;
    if (player->skill_cd_defend > 0) --player->skill_cd_defend;
}

void Game::player_attack() {
    if (state != GameState::Combat || !current_enemy) return;
    tick_cooldowns();
    current_enemy->take_damage(player->attack);
    play_sound_attack();
    log_message = "你攻击了 " + current_enemy->name + "，造成 " + std::to_string(player->attack) + " 点伤害。";
    if (!current_enemy->is_alive) {
        log_message += " " + current_enemy->name + " 被击败了！获得 " + std::to_string(10 * current_level) + " 经验值。";
        player->gain_exp(10 * current_level);
        dungeon->remove_enemy(current_enemy->x, current_enemy->y);
        state = GameState::Exploring;
        current_enemy = nullptr;
        return;
    }
    enemy_turn();
}

void Game::player_heavy_strike() {
    if (state != GameState::Combat || !current_enemy) return;
    if (!player || player->skill_cd_heavy > 0) {
        log_message = "💥 重击还在冷却中！";
        return;
    }
    tick_cooldowns();
    int dmg = player->attack * 2;
    current_enemy->take_damage(dmg);
    player->skill_cd_heavy = 3;
    play_sound_attack();
    log_message = "你发动了重击！对 " + current_enemy->name + " 造成 " + std::to_string(dmg) + " 点伤害！";
    if (!current_enemy->is_alive) {
        log_message += " " + current_enemy->name + " 被击败了！获得 " + std::to_string(10 * current_level) + " 经验值。";
        player->gain_exp(10 * current_level);
        dungeon->remove_enemy(current_enemy->x, current_enemy->y);
        state = GameState::Exploring;
        current_enemy = nullptr;
        return;
    }
    enemy_turn();
}

void Game::player_defend() {
    if (state != GameState::Combat || !current_enemy) return;
    if (!player || player->skill_cd_defend > 0) {
        log_message = "🛡 防御还在冷却中！";
        return;
    }
    tick_cooldowns();
    player->is_defending = true;
    player->skill_cd_defend = 2;
    log_message = "你摆出防御姿态，准备抵挡下一次攻击！";
    enemy_turn();
}

void Game::player_heal() {
    if (state != GameState::Combat || !current_enemy) return;
    tick_cooldowns();
    if (player->potions > 0) {
        player->heal();
        log_message = "使用了治疗药水，恢复了生命值。";
    } else {
        log_message = "没有药水了！";
        return;
    }
    enemy_turn();
}

void Game::player_flee() {
    if (state != GameState::Combat || !current_enemy) return;
    tick_cooldowns();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 1);
    if (dist(gen) == 0) {
        log_message = "逃跑成功！";
        play_sound_flee();
        state = GameState::Exploring;
        current_enemy = nullptr;
    } else {
        log_message = "逃跑失败！";
        play_sound_flee();
        enemy_turn();
    }
}

void Game::enemy_turn() {
    if (!current_enemy || !current_enemy->is_alive || !player) return;
    int dmg = current_enemy->attack;
    if (player->is_defending) {
        dmg = std::max(dmg / 2, 1);
        player->is_defending = false;
    }
    player->take_damage(dmg);
    play_sound_damage();
    log_message += " " + current_enemy->name + " 反击，造成 " + std::to_string(dmg) + " 点伤害。";
    if (!player->is_alive) {
        state = GameState::GameOver;
        log_message = "你被 " + current_enemy->name + " 击败了...";
        play_sound_gameover();
    }
}

void Game::save_game(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) return;
    out << "DUNGEON_SAVE_V2\n";
    out << current_level << "\n";
    out << dungeon->width << " " << dungeon->height << "\n";
    out << player->hp << " " << player->max_hp << " " << player->attack << " "
        << player->potions << " " << player->level << " " << player->exp << " " << player->exp_to_level << "\n";
    out << dungeon->player_x << " " << dungeon->player_y << "\n";
    out << dungeon->enemies.size() << "\n";
    for (auto& e : dungeon->enemies) {
        out << e->name << " " << e->hp << " " << e->max_hp << " " << e->attack << " "
            << e->symbol << " " << e->x << " " << e->y << " " << e->is_alive << "\n";
    }
    out << dungeon->items.size() << "\n";
    for (auto& item : dungeon->items) {
        out << item.x << " " << item.y << " " << item.symbol << " " << item.active << "\n";
    }
    for (int y = 0; y < dungeon->height; ++y) {
        for (int x = 0; x < dungeon->width; ++x) {
            out << static_cast<int>(dungeon->tiles[y][x]) << " ";
        }
        out << "\n";
    }
}

bool Game::load_game(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    player = std::make_unique<Player>();

    std::string header;
    in >> header;
    if (header == "DUNGEON_SAVE_V2") {
        in >> current_level;
        int w, h;
        in >> w >> h;
        dungeon = std::make_unique<Dungeon>(w, h, current_level);
    } else {
        current_level = std::stoi(header);
        dungeon = std::make_unique<Dungeon>(12, 12, current_level);
    }

    in >> player->hp >> player->max_hp >> player->attack >> player->potions >> player->level >> player->exp >> player->exp_to_level;
    in >> dungeon->player_x >> dungeon->player_y;
    player->x = dungeon->player_x;
    player->y = dungeon->player_y;
    size_t enemy_count;
    in >> enemy_count;
    dungeon->enemies.clear();
    for (size_t i = 0; i < enemy_count; ++i) {
        std::string name;
        int hp, max_hp, atk, x, y;
        char sym;
        bool alive;
        in >> name >> hp >> max_hp >> atk >> sym >> x >> y >> alive;
        std::unique_ptr<Enemy> e;
        if (sym == 'a') {
            e = std::make_unique<Archer>(name, hp, atk, sym, x, y);
        } else {
            e = std::make_unique<Enemy>(name, hp, atk, sym, x, y);
        }
        e->max_hp = max_hp;
        e->is_alive = alive;
        dungeon->enemies.push_back(std::move(e));
    }
    size_t item_count;
    in >> item_count;
    dungeon->items.clear();
    for (size_t i = 0; i < item_count; ++i) {
        int x, y;
        char sym;
        bool active;
        in >> x >> y >> sym >> active;
        std::string item_name = (sym == '+') ? "治疗药水" : "神秘宝箱";
        dungeon->items.push_back({x, y, sym, item_name, active});
    }
    for (int y = 0; y < dungeon->height; ++y) {
        for (int x = 0; x < dungeon->width; ++x) {
            int t;
            in >> t;
            dungeon->tiles[y][x] = static_cast<TileType>(t);
        }
    }
    state = GameState::Exploring;
    log_message = "存档已读取。";
    return true;
}
