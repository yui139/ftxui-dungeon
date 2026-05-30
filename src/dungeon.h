#pragma once
#include <vector>
#include <string>
#include <memory>
#include <random>
#include "entity.h"

enum class TileType { Floor, Wall, Exit };

struct MapObject {
    int x, y;
    char symbol;
    std::string name;
    bool active;
};

class Dungeon {
public:
    int width, height;
    int level_num;
    std::vector<std::vector<TileType>> tiles;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<MapObject> items;
    int player_x, player_y;

    Dungeon(int w = 12, int h = 12, int lvl = 1);

    void generate();
    bool move_player(int dx, int dy);
    Enemy* get_enemy_at(int x, int y);
    MapObject* get_item_at(int x, int y);
    void remove_item(int x, int y);
    void remove_enemy(int x, int y);
    bool is_walkable(int x, int y) const;
    char get_display_char(int x, int y) const;
    void update_enemies();

private:
    std::mt19937 rng;

    void place_walls();
    void place_entities();
    bool check_path(int sx, int sy, int ex, int ey);
};
