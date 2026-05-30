#include "dungeon.h"
#include <queue>
#include <utility>

Dungeon::Dungeon(int w, int h, int lvl)
    : width(w), height(h), level_num(lvl), player_x(1), player_y(1) {
    std::random_device rd;
    rng.seed(rd());
    tiles.assign(height, std::vector<TileType>(width, TileType::Floor));
}

void Dungeon::generate() {
    tiles.assign(height, std::vector<TileType>(width, TileType::Floor));
    enemies.clear();
    items.clear();
    player_x = 1;
    player_y = 1;

    place_walls();
    place_entities();
}

void Dungeon::place_walls() {
    for (int x = 0; x < width; ++x) {
        tiles[0][x] = TileType::Wall;
        tiles[height - 1][x] = TileType::Wall;
    }
    for (int y = 0; y < height; ++y) {
        tiles[y][0] = TileType::Wall;
        tiles[y][width - 1] = TileType::Wall;
    }

    std::uniform_int_distribution<int> dist(0, 99);
    for (int attempt = 0; attempt < 100; ++attempt) {
        for (int y = 1; y < height - 1; ++y) {
            for (int x = 1; x < width - 1; ++x) {
                if ((x == 1 && y == 1) || (x == width - 2 && y == height - 2)) continue;
                tiles[y][x] = (dist(rng) < 15) ? TileType::Wall : TileType::Floor;
            }
        }
        tiles[height - 2][width - 2] = TileType::Exit;
        if (check_path(1, 1, width - 2, height - 2)) break;
    }
}

bool Dungeon::check_path(int sx, int sy, int ex, int ey) {
    std::vector<std::vector<bool>> vis(height, std::vector<bool>(width, false));
    std::vector<std::pair<int, int>> q;
    q.push_back({sx, sy});
    vis[sy][sx] = true;
    size_t head = 0;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    while (head < q.size()) {
        auto [cx, cy] = q[head++];
        if (cx == ex && cy == ey) return true;
        for (int i = 0; i < 4; ++i) {
            int nx = cx + dx[i];
            int ny = cy + dy[i];
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !vis[ny][nx] && tiles[ny][nx] != TileType::Wall) {
                vis[ny][nx] = true;
                q.push_back({nx, ny});
            }
        }
    }
    return false;
}

void Dungeon::place_entities() {
    std::uniform_int_distribution<int> dx(1, width - 2);
    std::uniform_int_distribution<int> dy(1, height - 2);

    auto is_free = [&](int x, int y) -> bool {
        if ((x == 1 && y == 1) || (x == width - 2 && y == height - 2)) return false;
        if (tiles[y][x] != TileType::Floor) return false;
        if (get_enemy_at(x, y)) return false;
        if (get_item_at(x, y)) return false;
        return true;
    };

    int enemy_count = (level_num == 5) ? 9 : (2 + level_num);
    int hp_bonus = (level_num - 1) * 3;
    for (int i = 0; i < enemy_count; ++i) {
        int x, y, attempts = 0;
        do { x = dx(rng); y = dy(rng); } while (!is_free(x, y) && ++attempts < 100);
        if (attempts >= 100) continue;

        if (level_num == 3 && i == 0) {
            enemies.push_back(std::make_unique<Enemy>("魔王", 50, 8, 'B', x, y));
        } else if (level_num == 5 && i == 0) {
            enemies.push_back(std::make_unique<Enemy>("暗黑魔王", 80, 12, 'B', x, y));
        } else if (level_num == 5 && i == 1) {
            enemies.push_back(std::make_unique<Enemy>("深渊领主", 100, 15, 'L', x, y));
        } else if (level_num == 5 && i == 2) {
            enemies.push_back(std::make_unique<Enemy>("史莱姆", 15 + hp_bonus, 3, 's', x, y));
        } else if (level_num == 5 && i == 3) {
            enemies.push_back(std::make_unique<Enemy>("骷髅兵", 20 + hp_bonus, 4, 'k', x, y));
        } else if (level_num == 5 && i == 4) {
            enemies.push_back(std::make_unique<Archer>("骷髅弓箭手", 18 + hp_bonus, 5, 'a', x, y));
        } else if (level_num >= 4 && i % 3 == 1) {
            enemies.push_back(std::make_unique<Archer>("骷髅弓箭手", 18 + hp_bonus, 5, 'a', x, y));
        } else if (level_num >= 2 && i % 2 == 0) {
            enemies.push_back(std::make_unique<Enemy>("骷髅兵", 20 + hp_bonus, 4, 'k', x, y));
        } else {
            enemies.push_back(std::make_unique<Enemy>("史莱姆", 15 + hp_bonus, 3, 's', x, y));
        }
    }

    int potion_count = (level_num == 5) ? 3 : (1 + (level_num > 1 ? 1 : 0));
    for (int i = 0; i < potion_count; ++i) {
        int x, y, attempts = 0;
        do { x = dx(rng); y = dy(rng); } while (!is_free(x, y) && ++attempts < 100);
        if (attempts < 100) items.push_back({x, y, '+', "治疗药水", true});
    }

    if (level_num >= 2) {
        int x, y, attempts = 0;
        do { x = dx(rng); y = dy(rng); } while (!is_free(x, y) && ++attempts < 100);
        if (attempts < 100) items.push_back({x, y, '?', "神秘宝箱", true});
    }
}

bool Dungeon::move_player(int dx, int dy) {
    int nx = player_x + dx;
    int ny = player_y + dy;
    if (!is_walkable(nx, ny)) return false;
    player_x = nx;
    player_y = ny;
    return true;
}

Enemy* Dungeon::get_enemy_at(int x, int y) {
    for (auto& e : enemies) {
        if (e->is_alive && e->x == x && e->y == y) return e.get();
    }
    return nullptr;
}

MapObject* Dungeon::get_item_at(int x, int y) {
    for (auto& item : items) {
        if (item.active && item.x == x && item.y == y) return &item;
    }
    return nullptr;
}

void Dungeon::remove_item(int x, int y) {
    for (auto& item : items) {
        if (item.x == x && item.y == y) { item.active = false; return; }
    }
}

void Dungeon::remove_enemy(int x, int y) {
    for (auto& e : enemies) {
        if (e->x == x && e->y == y) { e->is_alive = false; return; }
    }
}

bool Dungeon::is_walkable(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    return tiles[y][x] != TileType::Wall;
}

char Dungeon::get_display_char(int x, int y) const {
    if (x == player_x && y == player_y) return '@';
    for (const auto& e : enemies) {
        if (e->is_alive && e->x == x && e->y == y) return e->symbol;
    }
    for (const auto& item : items) {
        if (item.active && item.x == x && item.y == y) return item.symbol;
    }
    if (tiles[y][x] == TileType::Wall) return '#';
    if (tiles[y][x] == TileType::Exit) return 'X';
    return '.';
}

void Dungeon::update_enemies() {
    std::uniform_int_distribution<int> move_dist(0, 99);
    std::uniform_int_distribution<int> dir_dist(0, 3);
    const int dx[4] = {0, 0, -1, 1};
    const int dy[4] = {-1, 1, 0, 0};

    for (auto& e : enemies) {
        if (!e->is_alive) continue;
        if (e->name == "魔王" || e->name == "暗黑魔王" || e->name == "深渊领主") continue;

        // 50% 概率不移动，避免移动太频繁
        if (move_dist(rng) < 50) continue;

        int d = dir_dist(rng);
        int nx = e->x + dx[d];
        int ny = e->y + dy[d];

        if (!is_walkable(nx, ny)) continue;
        if (tiles[ny][nx] == TileType::Exit) continue;
        if (nx == player_x && ny == player_y) continue;

        // 不能踩到其他活着的敌人
        bool blocked = false;
        for (auto& other : enemies) {
            if (other.get() != e.get() && other->is_alive && other->x == nx && other->y == ny) {
                blocked = true;
                break;
            }
        }
        if (blocked) continue;

        e->x = nx;
        e->y = ny;
    }
}
