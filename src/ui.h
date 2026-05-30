#pragma once
#include "game.h"
#include <ftxui/component/component.hpp>

class UI {
public:
    explicit UI(Game& game);
    void run();

private:
    Game& game;
    int tab_index = 0;

    ftxui::Component menu_tab;
    ftxui::Component story_tab;
    ftxui::Component explore_tab;
    ftxui::Component combat_tab;
    ftxui::Component gameover_tab;
    ftxui::Component victory_tab;
    ftxui::Component main_tab;

    void setup_menu(ftxui::ScreenInteractive& screen);
    void setup_story();
    void setup_explore();
    void setup_combat();
    void setup_endscreens();
};
