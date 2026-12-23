#pragma once
#include "GameTypes.h"
#include <random>

namespace MBA {
class GameEngine {
    std::mt19937 rng;
    std::vector<Question> questions;
    float waveDelay = 0;

    bool bossSpawned = false;
    float meteorRainTimer = 3.0f;
    void UpdateMeteorRain(float dt);
    Vec2 RandomPosition();
    void UpdatePlayer(float dt,bool up,bool down,bool left,bool right);
    void DamagePlayer(int amount,bool ignoreInvulnerability=false);
    void GainEXP(int amount);
    void SpawnWave();
    void SpawnEnemies(EnemyType type,int count,int hp,float radius,float speed);
    void UpdateEnemies(float dt);
    void FireEnemy(const Enemy& enemy,Vec2 direction);
    void UpdateBullets(float dt);
    void CollectDefeated();
    void GenerateItems();
    void UpdateItems();
    void InitializeQuestions();
    void AssignChestQuestions();
    void UpdateWave(float dt);
    bool OwnsWeapon(Weapon weapon) const;
public:
    // Public view retained for the existing WinForms renderer.
    State state = State::Ready;
    Player player;
    int wave = 1;
    bool doorActive = false;
    Vec2 doorPos{ 720, 520 };
    bool bossDoor = false;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<MeteorStrike> meteorStrikes;
    std::vector<Item> coins,traps,chests;
    Vec2 shop{740,60};
    Vec2 attackTarget{400,300};
    float attackFlash = 0;
    Weapon attackWeapon = Weapon::Sword;
    std::string message = "Press Start Game.";

    GameEngine();
    explicit GameEngine(unsigned int seed);
    void Start();
    void TogglePause();
    void Update(float dt,bool up,bool down,bool left,bool right);
    void Attack(Vec2 target);
    void CycleWeapon();
    int WeaponLevel() const;
    const char* WeaponName() const;
    Interaction FindInteraction() const;
    const Question& GetQuestion(int chestIndex) const;
    void AnswerChest(int chestIndex,int answer);
    std::vector<ShopProduct> GetShopProducts() const;
    void Buy(int option);
};
}
