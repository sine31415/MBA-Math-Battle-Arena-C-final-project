#pragma once
#include <string>
#include <vector>
#include <array>

namespace MBA {
constexpr float MapW = 800.0f, MapH = 600.0f;
constexpr float PlayerRadius = 15.0f;
constexpr float InteractionRange = 55.0f;
constexpr int MaxWaves = 3;
constexpr int MaxWeaponLevel = 5;

struct Vec2 { float x = 0, y = 0; };
enum class State { Ready, Running, Paused, Won, Lost };
enum class EnemyType { Chaser, Shooter, Elite, Boss };
enum class Weapon { Sword, MagicStaff, GreatSword };
enum class InteractType { None, Chest, Shop };
enum class ShopOption { Heal, BuyStaff, BuyGreatSword, RestoreSP, UpgradeWeapon, AttackBuff, SpeedBuff };

struct Player {
    Vec2 pos{400, 300};
    int hp = 100, maxHP = 100, level = 1, exp = 0, gold = 0, atk = 25;
    float sp = 100, maxSP = 100, invuln = 0, cooldown = 0;
    Weapon weapon = Weapon::Sword;
    bool staffOwned = false, greatOwned = false;
    float speed = 185.0f;
    std::array<int, 3> weaponLevels{{1, 1, 1}};
};
struct Enemy {
    Vec2 pos; EnemyType type; int hp, maxHP;
    float radius, speed, fireTimer = 0;
};
struct Bullet { Vec2 pos, vel; int damage; float life; bool friendly; };
struct Item { Vec2 pos; bool active = true; int questionIndex = -1; };
struct MeteorStrike {
    Vec2 pos;
    float warning = 1.0f;
    float explosion = 0.0f;
    bool impacted = false;
};
struct Question { std::string text; std::vector<std::string> choices; int correct; };
struct Interaction { InteractType type = InteractType::None; int index = -1; };
struct ShopProduct { ShopOption option; std::string name; int price; bool available; };
}
