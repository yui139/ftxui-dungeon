#include "entity.h"
#include "sound.h"
#include <algorithm>

Entity::Entity(std::string n, int h, int a, char s, int px, int py)
    : x(px), y(py), name(std::move(n)), hp(h), max_hp(h), attack(a), symbol(s), is_alive(true) {}

void Entity::take_damage(int dmg) {
    hp -= dmg;
    if (hp <= 0) {
        hp = 0;
        is_alive = false;
    }
}

void Entity::attack_target(Entity& target) {
    target.take_damage(attack);
}

std::string Entity::get_description() const {
    return name + " HP:" + std::to_string(hp) + "/" + std::to_string(max_hp);
}

std::vector<std::string> Entity::get_portrait() const {
    return {
        "   ???   ",
        "  未知   "
    };
}

Player::Player()
    : Entity("勇者", 30, 5, '@', 1, 1), potions(1), level(1), exp(0), exp_to_level(20),
      skill_cd_heavy(0), skill_cd_defend(0), is_defending(false) {}

void Player::heal() {
    if (potions > 0) {
        potions--;
        hp = std::min(hp + 15, max_hp);
    }
}

void Player::gain_exp(int amount) {
    exp += amount;
    if (exp >= exp_to_level) {
        level_up();
    }
}

void Player::level_up() {
    level++;
    exp -= exp_to_level;
    exp_to_level = level * 20;
    max_hp += 10;
    hp = max_hp;
    attack += 2;
    play_sound_levelup();
}

std::string Player::get_description() const {
    return "Lv." + std::to_string(level) + " " + name +
           " HP:" + std::to_string(hp) + "/" + std::to_string(max_hp) +
           " ATK:" + std::to_string(attack) + " POT:" + std::to_string(potions);
}

std::vector<std::string> Player::get_portrait() const {
    return {
        "    ⚔    ",
        "   /█\\   ",
        "   \\█/   ",
        "   / \\   ",
        "   勇者   "
    };
}

Enemy::Enemy(std::string n, int h, int a, char s, int px, int py)
    : Entity(std::move(n), h, a, s, px, py), ranged(false), range(0) {}

std::vector<std::string> Enemy::get_portrait() const {
    if (name == "史莱姆") {
        return {
            "  .---.  ",
            " ( o o ) ",
            "  `~~~'  ",
            "  史莱姆 "
        };
    } else if (name == "骷髅兵") {
        return {
            "   ___   ",
            "  /o o\\  ",
            "  \\_-_/  ",
            "  /| |\\  ",
            "  骷髅兵 "
        };
    } else if (name == "魔王" || name == "暗黑魔王") {
        return {
            "  \\   /  ",
            "   \\ /   ",
            "  (o o)  ",
            "  /| |\\  ",
            "  d   b  ",
            "  " + name + "   "
        };
    } else if (name == "深渊领主") {
        return {
            "  \\###/  ",
            "   \\#/   ",
            "  (o o)  ",
            "  /| |\\  ",
            "   d b   ",
            "  深渊领主"
        };
    } else if (name == "骷髅弓箭手") {
        return {
            "   >--->  ",
            "   /o o\\  ",
            "   \\_-_/  ",
            "   /| |\\  ",
            "  骷髅弓箭手"
        };
    }
    return {
        "   ???   ",
        "  " + name + "  "
    };
}

Archer::Archer(std::string n, int h, int a, char s, int px, int py)
    : Enemy(std::move(n), h, a, s, px, py) {
    ranged = true;
    range = 3;
}

std::vector<std::string> Archer::get_portrait() const {
    return {
        "   >--->  ",
        "   /o o\\  ",
        "   \\_-_/  ",
        "   /| |\\  ",
        "  骷髅弓箭手"
    };
}

std::string Enemy::ai_action(Player& player) {
    if (!is_alive) return name + " 已经倒下。";
    player.take_damage(attack);
    return name + " 攻击了你，造成 " + std::to_string(attack) + " 点伤害！";
}
