#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
GameEngine::GameEngine():GameEngine(std::random_device{}()) {}
GameEngine::GameEngine(unsigned int seed):rng(seed) { InitializeQuestions(); }
Vec2 GameEngine::RandomPosition() {
    std::uniform_real_distribution<float> x(40,MapW-40),y(40,MapH-40);
    return {x(rng),y(rng)};
}
void GameEngine::Start() {
    meteorRainTimer = 3.0f;
    meteorStrikes.clear();
    bossSpawned = false;
    doorActive = false;
    bossDoor = false;
    doorPos = { 720, 520 };
    player=Player{}; state=State::Running; wave=1; waveDelay=0;
    attackFlash=0; attackTarget=player.pos; attackWeapon=player.weapon;
    enemies.clear(); bullets.clear(); coins.clear(); traps.clear(); chests.clear();
    GenerateItems(); AssignChestQuestions(); SpawnWave();
}
void GameEngine::TogglePause() {
    if(state==State::Running) state=State::Paused;
    else if(state==State::Paused) state=State::Running;
}
void GameEngine::Update(float dt,bool up,bool down,bool left,bool right) {
    if(state!=State::Running || !std::isfinite(dt) || dt<=0) return;
    dt=(std::min)(dt,0.1f);
    UpdatePlayer(dt,up,down,left,right);
    UpdateItems();
    if(state!=State::Running) return;
    UpdateEnemies(dt);
    if (state != State::Running) return;
    UpdateMeteorRain(dt);
    if (state != State::Running) return;
    if(state!=State::Running) return;
    UpdateBullets(dt);
    if(state!=State::Running) return;
    CollectDefeated();
    UpdateWave(dt);
}
void GameEngine::UpdateMeteorRain(float dt) {
    constexpr float impactRadius = 42.0f;
    constexpr int meteorDamage = 30;
    constexpr float explosionDuration = 0.35f;

    for (auto it = meteorStrikes.begin(); it != meteorStrikes.end(); ) {
        if (!it->impacted) {
            it->warning -= dt;

            if (it->warning <= 0.0f) {
                it->impacted = true;
                it->explosion = explosionDuration;

                if (Math::Dist(player.pos, it->pos)
                    <= impactRadius + PlayerRadius)
                    DamagePlayer(meteorDamage);
            }
        }
        else {
            it->explosion -= dt;
        }

        if (it->impacted && it->explosion <= 0.0f)
            it = meteorStrikes.erase(it);
        else
            ++it;
    }
}
Interaction GameEngine::FindInteraction() const {
    if(state!=State::Running) return {};
    float best=InteractionRange; Interaction found;
    float d=Math::Dist(player.pos,shop);
    if(d<best) { best=d; found={InteractType::Shop,-1}; }
    for(int i=0;i<int(chests.size());++i) {
        d=Math::Dist(player.pos,chests[i].pos);
        if(chests[i].active && d<best) { best=d; found={InteractType::Chest,i}; }
    }
    return found;
}
}
