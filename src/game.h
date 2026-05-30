#pragma once
#include <string>
#include <memory>
#include "entity.h"
#include "dungeon.h"

enum class GameState { Menu, Story, Exploring, Combat, GameOver, Victory };

class Game {
public:
    GameState state;
    std::unique_ptr<Player> player;
    std::unique_ptr<Dungeon> dungeon;
    int current_level;
    std::string log_message;
    Enemy* current_enemy;

    Game();

    void new_game();
    void next_level();
    void move_player(int dx, int dy);
    void interact();
    void tick_cooldowns();
    void player_attack();
    void player_heal();
    void player_flee();
    void player_heavy_strike();
    void player_defend();
    void enemy_turn();

    void save_game(const std::string& filename);
    bool load_game(const std::string& filename);
};
