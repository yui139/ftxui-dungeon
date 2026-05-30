#pragma once
#include <string>
#include <vector>

class Entity {
public:
    int x, y;
    std::string name;
    int hp;
    int max_hp;
    int attack;
    char symbol;
    bool is_alive;

    Entity(std::string n, int h, int a, char s, int px = -1, int py = -1);
    virtual ~Entity() = default;

    void take_damage(int dmg);
    virtual void attack_target(Entity& target);
    virtual std::string get_description() const;
    virtual std::vector<std::string> get_portrait() const;
};

class Player : public Entity {
public:
    int potions;
    int level;
    int exp;
    int exp_to_level;
    int skill_cd_heavy;
    int skill_cd_defend;
    bool is_defending;

    Player();

    void heal();
    void gain_exp(int amount);
    void level_up();
    std::string get_description() const override;
    std::vector<std::string> get_portrait() const override;
};

class Enemy : public Entity {
public:
    bool ranged;
    int range;

    Enemy(std::string n, int h, int a, char s, int px = -1, int py = -1);
    std::string ai_action(Player& player);
    std::vector<std::string> get_portrait() const override;
};

class Archer : public Enemy {
public:
    Archer(std::string n, int h, int a, char s, int px = -1, int py = -1);
    std::vector<std::string> get_portrait() const override;
};
