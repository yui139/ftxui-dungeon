#include "ui.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

using namespace ftxui;

// ---------- helpers ----------

static Element hp_bar_fancy(int cur, int max, Color c)
{
    float ratio = max > 0 ? float(cur) / float(max) : 0.0f;
    int bar_width = 10;
    int filled = static_cast<int>(ratio * bar_width);
    int empty = bar_width - filled;
    std::string bar_str;
    for (int i = 0; i < filled; ++i)
        bar_str += "█";
    for (int i = 0; i < empty; ++i)
        bar_str += "░";
    int pct = static_cast<int>(ratio * 100);
    return hbox({
        text(bar_str) | color(c),
        text(" " + std::to_string(cur) + "/" + std::to_string(max)) | bold | color(c),
        text(" (" + std::to_string(pct) + "%)") | dim | color(c),
    });
}

static Element exp_bar_fancy(int cur, int max)
{
    float ratio = max > 0 ? float(cur) / float(max) : 0.0f;
    int bar_width = 8;
    int filled = static_cast<int>(ratio * bar_width);
    int empty = bar_width - filled;
    std::string bar_str;
    for (int i = 0; i < filled; ++i)
        bar_str += "▪";
    for (int i = 0; i < empty; ++i)
        bar_str += "▫";
    return hbox({
        text(bar_str) | color(Color::BlueLight),
        text(" " + std::to_string(cur) + "/" + std::to_string(max)) | dim | color(Color::BlueLight),
    });
}

static std::vector<Element> ascii_title()
{
    return {
        text("  ██████╗ ██╗   ██╗███╗   ██╗ ██████╗ ███████╗ ██████╗ ███╗   ██╗ ") | color(Color::Gold1),
        text("  ██╔══██╗██║   ██║████╗  ██║██╔════╝ ██╔════╝██╔═══██╗████╗  ██║ ") | color(Color::Yellow),
        text("  ██║  ██║██║   ██║██╔██╗ ██║██║  ███╗█████╗  ██║   ██║██╔██╗ ██║ ") | color(Color::Gold1),
        text("  ██║  ██║██║   ██║██║╚██╗██║██║   ██║██╔══╝  ██║   ██║██║╚██╗██║ ") | color(Color::Yellow),
        text("  ██████╔╝╚██████╔╝██║ ╚████║╚██████╔╝███████╗╚██████╔╝██║ ╚████║ ") | color(Color::Gold1),
        text("  ╚═════╝  ╚═════╝ ╚═╝  ╚═══╝ ╚═════╝ ╚══════╝ ╚═════╝ ╚═╝  ╚═══╝ ") | color(Color::Yellow),
    };
}

static Element gameover_ascii()
{
    return vbox({
        text("   ██████╗  █████╗ ███╗   ███╗███████╗     ██████╗ ██╗   ██╗███████╗██████╗  ") | color(Color::Red),
        text("  ██╔════╝ ██╔══██╗████╗ ████║██╔════╝    ██╔═══██╗██║   ██║██╔════╝██╔══██╗ ") | color(Color::RedLight),
        text("  ██║  ███╗███████║██╔████╔██║█████╗      ██║   ██║██║   ██║█████╗  ██████╔╝ ") | color(Color::Red),
        text("  ██║   ██║██╔══██║██║╚██╔╝██║██╔══╝      ██║   ██║╚██╗ ██╔╝██╔══╝  ██╔══██╗ ") | color(Color::RedLight),
        text("  ╚██████╔╝██║  ██║██║ ╚═╝ ██║███████╗    ╚██████╔╝ ╚████╔╝ ███████╗██║  ██║ ") | color(Color::Red),
        text("   ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝     ╚═════╝   ╚═══╝  ╚══════╝╚═╝  ╚═╝ ") | color(Color::RedLight),
    });
}

static Element victory_ascii()
{
    return vbox({
        text("  ██╗   ██╗██╗ ██████╗████████╗ ██████╗ ██████╗ ██╗   ██╗ ") | color(Color::Green),
        text("  ██║   ██║██║██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗╚██╗ ██╔╝ ") | color(Color::GreenLight),
        text("  ██║   ██║██║██║        ██║   ██║   ██║██████╔╝ ╚████╔╝  ") | color(Color::Green),
        text("  ╚██╗ ██╔╝██║██║        ██║   ██║   ██║██╔══██╗  ╚██╔╝   ") | color(Color::GreenLight),
        text("   ╚████╔╝ ██║╚██████╗   ██║   ╚██████╔╝██║  ██║   ██║    ") | color(Color::Green),
        text("    ╚═══╝  ╚═╝ ╚═════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝    ") | color(Color::GreenLight),
    });
}

static Element portrait_element(const std::vector<std::string> &lines, Color c)
{
    Elements elems;
    for (const auto &line : lines)
    {
        elems.push_back(text(line) | hcenter | color(c));
    }
    return vbox(std::move(elems));
}

static Element vs_box()
{
    return vbox({
               text("╔═════╗") | color(Color::Yellow),
               text("║ VS  ║") | color(Color::Yellow) | bold,
               text("╚═════╝") | color(Color::Yellow),
           }) |
           center;
}

static Element banner(const std::string &msg, Color c)
{
    return hbox({
               text("═══ ") | color(c),
               text(msg) | bold | color(c),
               text(" ═══") | color(c),
           }) |
           hcenter;
}

static Element fancy_banner(const std::string& msg, Color c) {
    return hbox({
        text("◆═══ ") | color(c),
        text(msg) | bold | color(c),
        text(" ═══◆") | color(c),
    }) | hcenter;
}

// ---------- UI methods ----------

UI::UI(Game &g) : game(g) {}

void UI::setup_menu(ScreenInteractive &screen)
{
    auto menu_log = std::make_shared<std::string>();
    auto btn_new = Button("▶ 开始新游戏", [&, menu_log]
                          {
        menu_log->clear();
        game.state = GameState::Story;
        tab_index = 5; });
    auto btn_load = Button("📂 读取存档", [&, menu_log]
                           {
        if (game.load_game("save.txt")) {
            menu_log->clear();
            tab_index = 1;
        } else {
            *menu_log = "⚠ 没有找到存档文件！";
        } });
    auto btn_quit = Button("✕ 退出游戏", screen.ExitLoopClosure());

    auto container = Container::Vertical(Components{btn_new, btn_load, btn_quit});
    menu_tab = Renderer(container, [container, menu_log]
                        {
        auto title_box = vbox(ascii_title()) | center;

        auto subtitle = vbox(Elements{
            text("═══════════════════════") | color(Color::Gold1) | hcenter,
            text("微型地牢爬行者 v2.5") | bold | hcenter | color(Color::Cyan),
            text("═══════════════════════") | color(Color::Gold1) | hcenter,
        }) | center;

        auto button_box = container->Render() | center;

        Elements inner_elems = {
            subtitle,
            separatorEmpty(),
            separatorEmpty(),
            button_box,
        };
        if (!menu_log->empty()) {
            inner_elems.push_back(separatorEmpty());
            inner_elems.push_back(text(*menu_log) | hcenter | color(Color::RedLight) | bold);
        }

        auto inner_box = vbox(std::move(inner_elems))
            | borderStyled(BorderStyle::ROUNDED, Color::GrayLight)
            | size(WIDTH, GREATER_THAN, 42);

        auto outer = vbox(Elements{
            title_box,
            separatorEmpty(),
            inner_box | center,
            separatorEmpty(),
            text("© 2025 地下城传说") | dim | hcenter | color(Color::GrayDark),
        }) | center;

        return outer; });
}

void UI::setup_story()
{
    story_tab = Renderer([&](bool focused) {
        auto story_box = vbox(Elements{
            text("═══════════════════════════════════════") | hcenter | color(Color::Gold1),
            separatorEmpty(),
            text("古老的预言曾说，当五颗星连珠之时，") | hcenter | color(Color::GrayLight),
            text("沉睡于地下城深处的黑暗将再度苏醒。") | hcenter | color(Color::White),
            text("你是被命运选中的勇者，肩负封印魔王的使命。") | hcenter | color(Color::GrayLight),
            text("踏入这座充满未知与危险的地下城，") | hcenter | color(Color::White),
            text("消灭一切邪恶，拯救这个世界……") | hcenter | color(Color::Yellow),
            separatorEmpty(),
            text("═══════════════════════════════════════") | hcenter | color(Color::Gold1),
        }) | center;

        return vbox(Elements{
            text("◆ 序章 ◆") | bold | hcenter | color(Color::Gold1),
            separatorEmpty(),
            story_box | borderStyled(BorderStyle::ROUNDED, Color::GrayLight) | size(WIDTH, GREATER_THAN, 46),
            separatorEmpty(),
            separatorEmpty(),
            text(">> 按 Enter 开始冒险 <<") | hcenter | bold | blink | color(Color::Yellow),
        }) | center | borderStyled(BorderStyle::DOUBLE, Color::Gold1);
    });

    story_tab |= CatchEvent([&](Event event) {
        if (event == Event::Return) {
            game.new_game();
            tab_index = 1;
            return true;
        }
        return false;
    });
}

void UI::setup_explore()
{
    explore_tab = Renderer([&](bool focused)
                           {
        // ---- 顶部状态栏 ----
        Element status_bar;
        int alive_enemies = 0;
        if (game.dungeon) {
            for (const auto& e : game.dungeon->enemies) {
                if (e->is_alive) ++alive_enemies;
            }
        }
        if (game.player) {
            auto p = game.player.get();
            auto status_inner = hbox(Elements{
                text("⚔ ") | color(Color::Cyan),
                text("勇者 Lv." + std::to_string(p->level)) | bold | color(Color::Cyan),
                text(" │ ") | color(Color::GrayDark),
                text("HP ") | color(Color::RedLight),
                hp_bar_fancy(p->hp, p->max_hp, Color::Red),
                text(" │ ") | color(Color::GrayDark),
                text("EXP ") | color(Color::BlueLight),
                exp_bar_fancy(p->exp, p->exp_to_level),
                text(" │ ") | color(Color::GrayDark),
                text("💊" + std::to_string(p->potions)) | color(Color::Magenta),
                text(" │ ") | color(Color::GrayDark),
                text("👹" + std::to_string(alive_enemies)) | color(Color::RedLight),
            }) | hcenter;
            status_bar = status_inner | borderStyled(BorderStyle::LIGHT, Color::GrayDark);
        } else {
            status_bar = text("") | borderStyled(BorderStyle::LIGHT, Color::GrayDark);
        }

        // ---- 地图 ----
        Color level_color = Color::Green;
        if (game.current_level == 2) level_color = Color::Yellow;
        else if (game.current_level >= 3) level_color = Color::Red;

        std::vector<Element> rows;
        if (game.dungeon) {
            for (int y = 0; y < game.dungeon->height; ++y) {
                std::vector<Element> cols;
                for (int x = 0; x < game.dungeon->width; ++x) {
                    char c = game.dungeon->get_display_char(x, y);
                    std::string s(1, c);
                    Element cell;

                    if (x == game.dungeon->player_x && y == game.dungeon->player_y) {
                        cell = text("@") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | bgcolor(Color::Green) | color(Color::Black) | bold;
                    } else if (c == '#') {
                        cell = text("█") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::GrayLight) | bgcolor(Color::GrayDark);
                    } else if (c == 'X') {
                        cell = text("▼") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::Magenta) | bgcolor(Color::Black);
                    } else if (c == 's') {
                        cell = text("o") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::White) | bgcolor(Color::Green) | bold;
                    } else if (c == 'k') {
                        cell = text("k") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::RedLight) | bold;
                    } else if (c == 'a') {
                        cell = text("a") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::Yellow) | bold;
                    } else if (c == 'B') {
                        cell = text("M") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::White) | bgcolor(Color::Red) | bold;
                    } else if (c == 'L') {
                        cell = text("L") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::White) | bgcolor(Color::RedLight) | bold;
                    } else if (c == '+') {
                        cell = text("♥") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::Cyan) | bold;
                    } else if (c == '?') {
                        cell = text("?") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::Yellow) | bold;
                    } else {
                        cell = text("·") | center | size(WIDTH, EQUAL, 2) | size(HEIGHT, EQUAL, 1)
                               | color(Color::GrayDark) | dim;
                    }
                    cols.push_back(cell);
                }
                rows.push_back(hbox(std::move(cols)));
            }
        }

        auto map_box = vbox(std::move(rows)) | borderStyled(BorderStyle::ROUNDED, level_color);

        // ---- 图例 ----
        auto legend = vbox(Elements{
            text(" 图例 ") | bold | hcenter | color(Color::Cyan),
            separator(),
            hbox(Elements{text(" @ ") | bgcolor(Color::Green) | color(Color::Black), text(" 玩家")}),
            hbox(Elements{text(" █ ") | color(Color::GrayLight) | bgcolor(Color::GrayDark), text(" 墙壁")}),
            hbox(Elements{text(" · ") | dim | color(Color::GrayDark), text(" 地板")}),
            hbox(Elements{text(" ▼ ") | color(Color::Magenta), text(" 出口")}),
            hbox(Elements{text(" o ") | color(Color::White) | bgcolor(Color::Green) | bold, text(" 史莱姆")}),
            hbox(Elements{text(" k ") | color(Color::RedLight) | bold, text(" 骷髅兵")}),
            hbox(Elements{text(" a ") | color(Color::Yellow) | bold, text(" 骷髅弓箭手")}),
            hbox(Elements{text(" M ") | color(Color::White) | bgcolor(Color::Red) | bold, text(" 魔王")}),
            hbox(Elements{text(" L ") | color(Color::White) | bgcolor(Color::RedLight) | bold, text(" 深渊领主")}),
            hbox(Elements{text(" ♥ ") | color(Color::Cyan) | bold, text(" 药水")}),
            hbox(Elements{text(" ? ") | color(Color::Yellow) | bold, text(" 宝箱")}),
            separator(),
            text(" 第 " + std::to_string(game.current_level) + " 层 ") | bold | hcenter | color(Color::Yellow),
        }) | borderStyled(BorderStyle::ROUNDED, Color::Cyan) | size(WIDTH, GREATER_THAN, 16);

        auto map_with_legend = hbox(Elements{
            map_box | center,
            separatorEmpty(),
            legend | vcenter,
        });

        // ---- 日志面板 ----
        auto log_panel = vbox(Elements{
            text(" 📜 冒险日志 ") | bold | hcenter | color(Color::Yellow),
            separator(),
            hbox({
                text("▸ ") | color(Color::Yellow),
                text(game.log_message) | color(Color::White),
            }) | hcenter | flex,
        }) | borderStyled(BorderStyle::ROUNDED, Color::Yellow) | size(WIDTH, GREATER_THAN, 40);

        auto hint = hbox({
            text("◈ ") | color(Color::GrayDark),
            text("[WASD/方向键]移动  [Enter]互动/下一层  [I]背包  [Q]保存退出") | dim | color(Color::GrayDark),
            text(" ◈") | color(Color::GrayDark),
        }) | hcenter;

        return vbox(Elements{
            status_bar | hcenter,
            separatorEmpty(),
            map_with_legend | center,
            separatorEmpty(),
            log_panel | center,
            separatorEmpty(),
            hint,
        }); });

    explore_tab |= CatchEvent([&](Event event)
                              {
        if (!game.dungeon || !game.player) return false;
        bool handled = false;
        if (event == Event::Character('w') || event == Event::ArrowUp) {
            game.move_player(0, -1); handled = true;
        } else if (event == Event::Character('s') || event == Event::ArrowDown) {
            game.move_player(0, 1); handled = true;
        } else if (event == Event::Character('a') || event == Event::ArrowLeft) {
            game.move_player(-1, 0); handled = true;
        } else if (event == Event::Character('d') || event == Event::ArrowRight) {
            game.move_player(1, 0); handled = true;
        } else if (event == Event::Return) {
            game.interact(); handled = true;
        } else if (event == Event::Character('i')) {
            game.log_message = "🎒 背包：治疗药水 x" + std::to_string(game.player->potions);
            handled = true;
        } else if (event == Event::Character('q')) {
            game.save_game("save.txt");
            tab_index = 0;
            handled = true;
        }

        if (handled) {
            if (game.state == GameState::Combat) tab_index = 2;
            else if (game.state == GameState::GameOver) tab_index = 3;
            else if (game.state == GameState::Victory) tab_index = 4;
        }
        return handled; });
}

void UI::setup_combat()
{
    auto btn_attack = Button("⚔ 攻击", [&]
                             {
        game.player_attack();
        if (game.state == GameState::GameOver) tab_index = 3;
        else if (game.state == GameState::Exploring) tab_index = 1; });
    auto btn_heavy = Button("💥 重击", [&]
                            {
        game.player_heavy_strike();
        if (game.state == GameState::GameOver) tab_index = 3;
        else if (game.state == GameState::Exploring) tab_index = 1; });
    auto btn_defend = Button("🛡 防御", [&]
                             {
        game.player_defend();
        if (game.state == GameState::GameOver) tab_index = 3;
        else if (game.state == GameState::Exploring) tab_index = 1; });
    auto btn_heal = Button("💊 使用药水", [&]
                           {
        game.player_heal();
        if (game.state == GameState::GameOver) tab_index = 3;
        else if (game.state == GameState::Exploring) tab_index = 1; });
    auto btn_flee = Button("🏃 逃跑", [&]
                           {
        game.player_flee();
        if (game.state == GameState::GameOver) tab_index = 3;
        else if (game.state == GameState::Exploring) tab_index = 1; });

    auto row1 = Container::Horizontal(Components{btn_attack, btn_heavy});
    auto row2 = Container::Horizontal(Components{btn_defend, btn_heal});
    auto container = Container::Vertical(Components{row1, row2, btn_flee});
    combat_tab = Renderer(container, [&, container]
                          {
        Element player_panel, enemy_panel;

        if (game.player) {
            auto p = game.player.get();
            std::string heavy_status = p->skill_cd_heavy > 0
                ? std::string("冷却(") + std::to_string(p->skill_cd_heavy) + ")"
                : "就绪";
            std::string defend_status = p->skill_cd_defend > 0
                ? std::string("冷却(") + std::to_string(p->skill_cd_defend) + ")"
                : "就绪";
            player_panel = vbox(Elements{
                portrait_element(game.player->get_portrait(), Color::Cyan) | hcenter,
                separator(),
                hp_bar_fancy(p->hp, p->max_hp, Color::Cyan),
                text("ATK: " + std::to_string(p->attack)) | hcenter | color(Color::White),
                text("Lv." + std::to_string(p->level)) | hcenter | dim,
                text("💊 x" + std::to_string(p->potions)) | hcenter | color(Color::Magenta),
                text("💥 重击: " + heavy_status) | hcenter | color(p->skill_cd_heavy > 0 ? Color::GrayDark : Color::Yellow),
                text("🛡 防御: " + defend_status) | hcenter | color(p->skill_cd_defend > 0 ? Color::GrayDark : Color::Yellow),
            }) | borderStyled(BorderStyle::ROUNDED, Color::Cyan) | size(WIDTH, EQUAL, 28);
        } else {
            player_panel = text("") | size(WIDTH, EQUAL, 28);
        }

        if (game.current_enemy) {
            auto e = game.current_enemy;
            enemy_panel = vbox(Elements{
                portrait_element(e->get_portrait(), Color::Red) | hcenter,
                separator(),
                hp_bar_fancy(e->hp, e->max_hp, Color::Red),
                text("ATK: " + std::to_string(e->attack)) | hcenter | color(Color::White),
                text("Symbol: " + std::string(1, e->symbol)) | hcenter | dim,
            }) | borderStyled(BorderStyle::ROUNDED, Color::Red) | size(WIDTH, EQUAL, 28);
        } else {
            enemy_panel = text("") | size(WIDTH, EQUAL, 28);
        }

        auto combat_area = hbox(Elements{
            player_panel | flex,
            vs_box() | size(WIDTH, EQUAL, 7) | center,
            enemy_panel | flex,
        }) | center;

        auto log_box = vbox(Elements{
            text(" 战斗记录 ") | bold | hcenter | color(Color::Yellow),
            separator(),
            hbox({
                text("▸ ") | color(Color::Yellow),
                text(game.log_message) | color(Color::White),
            }) | hcenter,
        }) | borderStyled(BorderStyle::ROUNDED, Color::Yellow) | size(WIDTH, GREATER_THAN, 40);

        return vbox(Elements{
            fancy_banner("⚔ 战斗开始！ ⚔", Color::Red),
            separatorEmpty(),
            combat_area,
            separatorEmpty(),
            log_box | center,
            separatorEmpty(),
            container->Render() | center,
        }) | center | borderStyled(BorderStyle::DOUBLE, Color::Red); });
}

void UI::setup_endscreens()
{
    auto btn_menu_go = Button("返回主菜单", [&]
                              { tab_index = 0; });
    auto go_container = Container::Vertical(Components{btn_menu_go});
    gameover_tab = Renderer(go_container, [&, go_container]
                            {
        Elements elems = {
            gameover_ascii() | center,
            separatorEmpty(),
        };
        if (game.player) {
            auto p = game.player.get();
            elems.push_back(
                vbox(Elements{
                    text(" 冒险统计 ") | bold | hcenter | color(Color::Yellow),
                    separator(),
                    hbox(Elements{
                        text("最终等级 ") | color(Color::Cyan),
                        text("Lv." + std::to_string(p->level)) | bold | color(Color::Yellow),
                    }) | hcenter,
                    hbox(Elements{
                        text("生命值 ") | color(Color::Cyan),
                        text(std::to_string(p->hp) + "/" + std::to_string(p->max_hp)) | bold | color(Color::Yellow),
                    }) | hcenter,
                    hbox(Elements{
                        text("到达层数 ") | color(Color::Cyan),
                        text(std::to_string(game.current_level)) | bold | color(Color::Yellow),
                    }) | hcenter,
                }) | borderStyled(BorderStyle::ROUNDED, Color::Yellow) | size(WIDTH, GREATER_THAN, 24) | center
            );
            elems.push_back(separatorEmpty());
        }
        elems.push_back(text(game.log_message) | hcenter | color(Color::Yellow));
        elems.push_back(separatorEmpty());
        elems.push_back(go_container->Render() | center);

        return vbox(std::move(elems)) | center | borderStyled(BorderStyle::DOUBLE, Color::Red); });

    auto btn_menu_vic = Button("返回主菜单", [&]
                               { tab_index = 0; });
    auto vic_container = Container::Vertical(Components{btn_menu_vic});
    victory_tab = Renderer(vic_container, [&, vic_container]
                           {
        auto epilogue = vbox(Elements{
            text("═══════════════════════════════════════") | hcenter | color(Color::Gold1),
            separatorEmpty(),
            text("随着深渊领主的倒下，地下城的黑暗逐渐消散。") | hcenter | color(Color::White),
            text("阳光穿透层层岩石，照亮了你疲惫却坚毅的脸庞。") | hcenter | color(Color::White),
            text("村民们欢呼着迎接英雄的归来，") | hcenter | color(Color::White),
            text("而你的名字，将被吟游诗人传唱千古。") | hcenter | color(Color::White),
            text("传说，从未结束……") | hcenter | color(Color::Yellow),
            separatorEmpty(),
            text("═══════════════════════════════════════") | hcenter | color(Color::Gold1),
        }) | center;

        Elements elems = {
            victory_ascii() | center,
            separatorEmpty(),
            epilogue,
            separatorEmpty(),
        };
        if (game.player) {
            auto p = game.player.get();
            elems.push_back(
                vbox(Elements{
                    text(" 通关统计 ") | bold | hcenter | color(Color::Yellow),
                    separator(),
                    hbox(Elements{
                        text("通关等级 ") | color(Color::Cyan),
                        text("Lv." + std::to_string(p->level)) | bold | color(Color::Yellow),
                    }) | hcenter,
                    hbox(Elements{
                        text("生命值 ") | color(Color::Cyan),
                        text(std::to_string(p->hp) + "/" + std::to_string(p->max_hp)) | bold | color(Color::Yellow),
                    }) | hcenter,
                    hbox(Elements{
                        text("剩余药水 ") | color(Color::Cyan),
                        text(std::to_string(p->potions)) | bold | color(Color::Yellow),
                    }) | hcenter,
                }) | borderStyled(BorderStyle::ROUNDED, Color::Yellow) | size(WIDTH, GREATER_THAN, 24) | center
            );
            elems.push_back(separatorEmpty());
        }
        elems.push_back(text(game.log_message) | hcenter | color(Color::Yellow));
        elems.push_back(separatorEmpty());
        elems.push_back(vic_container->Render() | center);

        return vbox(std::move(elems)) | center | borderStyled(BorderStyle::DOUBLE, Color::Green); });
}

void UI::run()
{
    auto screen = ScreenInteractive::Fullscreen();
    setup_menu(screen);
    setup_story();
    setup_explore();
    setup_combat();
    setup_endscreens();
    main_tab = Container::Tab(Components{menu_tab, explore_tab, combat_tab, gameover_tab, victory_tab, story_tab}, &tab_index);
    screen.Loop(main_tab);
}
