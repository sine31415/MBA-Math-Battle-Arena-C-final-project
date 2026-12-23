#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {

void GameEngine::SpawnEnemies(
    EnemyType type, int count,
    int hp, float r, float speed)
{
    for (int i = 0; i < count; ++i)
    {
        Vec2 p = RandomPosition();
        int edge = int(rng() % 4);

        if (edge == 0) p.x = r + 4;
        if (edge == 1) p.x = MapW - r - 4;
        if (edge == 2) p.y = r + 4;
        if (edge == 3) p.y = MapH - r - 4;

        if (Math::Dist(p, player.pos) < 130)
        {
            p = {
                player.pos.x < MapW / 2 ?
                    MapW - r - 4 : r + 4,
                player.pos.y < MapH / 2 ?
                    MapH - r - 4 : r + 4
            };
        }

        enemies.push_back({
            p, type, hp, hp, r, speed,
            0.7f + float(rng() % 100) / 100.0f
            });
    }
}

void GameEngine::FireEnemy(const Enemy& e,Vec2 aim) {
    if(Math::Length(aim)<0.001f) aim={1,0};
    auto fire=[&](Vec2 direction,int damage,float speed) {
        bullets.push_back({e.pos,Math::Scale(direction,speed),damage,4.0f,false});
    };
    if(e.type==EnemyType::Boss && e.hp<=e.maxHP/2) {
        // Phase 2: three aimed projectiles in a fan.
        for(int i=-1;i<=1;++i) fire(Math::Rotate(aim,0.28f*i),16,220);
    } else fire(aim,e.type==EnemyType::Boss?16:10,190);
}
void GameEngine::UpdateEnemies(float dt) {
    for(auto& e:enemies) {
        if(e.hp<=0) continue;
        Vec2 d=Math::Sub(player.pos,e.pos); float distance=Math::Length(d);
        Vec2 u=Math::Unit(d);
        float speed=e.speed;
        if(e.type==EnemyType::Boss && e.hp<=e.maxHP/2) speed*=1.25f;
        if(e.type!=EnemyType::Shooter || distance>185) Math::Move(e.pos,u,speed*dt);
        else if(distance<115) Math::Move(e.pos,u,-speed*dt);
        Math::Bound(e.pos,e.radius);
        d=Math::Sub(player.pos,e.pos); distance=Math::Length(d);
        if(e.type==EnemyType::Shooter || e.type==EnemyType::Boss) {
            // Boss meteor rain
            if (e.type == EnemyType::Boss) {
                meteorRainTimer -= dt;

                if (meteorRainTimer <= 0.0f) {
                    // 一顆瞄準玩家，另外七顆隨機落下
                    meteorStrikes.push_back({
                        player.pos, 1.0f, 0.0f, false
                        });

                    for (int i = 0; i < 7; ++i) {
                        meteorStrikes.push_back({
                            RandomPosition(), 1.0f, 0.0f, false
                            });
                    }

                    // Boss 血量低於一半時，攻擊間隔縮短
                    meteorRainTimer =
                        e.hp <= e.maxHP / 2 ? 6.0f : 8.0f;

                    message = "BOSS: METEOR RAIN! Dodge the marked areas!";
                }
            }
            e.fireTimer-=dt;
            if(e.fireTimer<=0 && distance<420) {
                FireEnemy(e,Math::Unit(d));
                e.fireTimer=e.type==EnemyType::Boss?(e.hp<=e.maxHP/2?0.5f:0.7f):1.7f;
            }
        }
        if(distance<e.radius+PlayerRadius) DamagePlayer(e.type==EnemyType::Boss?22:e.type==EnemyType::Elite?15:8);
        if(state!=State::Running) return;
    }
}
}
