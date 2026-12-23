#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
bool GameEngine::OwnsWeapon(Weapon w) const {
    return w==Weapon::Sword || (w==Weapon::MagicStaff && player.staffOwned) || (w==Weapon::GreatSword && player.greatOwned);
}
int GameEngine::WeaponLevel() const { return player.weaponLevels.at(static_cast<int>(player.weapon)); }
const char* GameEngine::WeaponName() const {
    switch(player.weapon) { case Weapon::MagicStaff:return "Magic Staff"; case Weapon::GreatSword:return "Great Sword"; default:return "Sword"; }
}
void GameEngine::CycleWeapon() {
    if(state!=State::Running) return;
    for(int i=1;i<=3;++i) {
        Weapon w=static_cast<Weapon>((int(player.weapon)+i)%3);
        if(OwnsWeapon(w)) { player.weapon=w; break; }
    }
}
void GameEngine::Attack(Vec2 target) {
    if(state!=State::Running || player.cooldown>0 || !std::isfinite(target.x) || !std::isfinite(target.y)) return;
    Vec2 aim=Math::Unit(Math::Sub(target,player.pos));
    if(Math::Length(aim)<0.001f) aim={1,0};
    Weapon w=player.weapon;
    float cost=w==Weapon::Sword?0.0f:w==Weapon::MagicStaff?10.0f:18.0f;
    if(player.sp<cost) { message="Not enough SP!"; return; }
    player.sp-=cost; player.cooldown=w==Weapon::Sword?0.34f:w==Weapon::MagicStaff?0.42f:0.72f;
    attackFlash=0.15f; attackWeapon=w;
    attackTarget=Math::Add(player.pos,Math::Scale(aim,w==Weapon::Sword?76.0f:60.0f));
    int damage=player.atk+8*(WeaponLevel()-1);
    if(w==Weapon::MagicStaff) {
        bullets.push_back({player.pos,Math::Scale(aim,420),damage+15,1.6f,true});
    } else {
        float range=w==Weapon::Sword?76.0f:108.0f;
        for(auto& e:enemies) {
            Vec2 v=Math::Sub(e.pos,player.pos); float n=Math::Length(v);
            if(e.hp>0 && n<=range+e.radius && (w==Weapon::GreatSword || n<0.01f || Math::Dot(aim,Math::Unit(v))>=0.15f))
                e.hp-=damage+(w==Weapon::GreatSword?20:0);
        }
    }
    CollectDefeated();
    if(enemies.empty() && wave==MaxWaves) UpdateWave(0);
}
void GameEngine::UpdateBullets(float dt) {
    for(auto& b:bullets) {
        if(b.life<=0) continue;
        Vec2 prev=b.pos;
        Math::Move(b.pos,b.vel,(std::min)(dt,b.life)); b.life-=dt;
        if(b.friendly) {
            Enemy* hit=nullptr; float best=2.0f;
            for(auto& e:enemies) if(e.hp>0) {
                float t=Math::SegmentHit(prev,b.pos,e.pos,e.radius+4);
                if(t>=0 && t<best) { best=t; hit=&e; }
            }
            if(hit) { hit->hp-=b.damage; b.life=0; }
        } else if(Math::SegmentHit(prev,b.pos,player.pos,PlayerRadius+4)>=0) {
            DamagePlayer(b.damage); b.life=0;
        }
        if(b.pos.x<0 || b.pos.x>MapW || b.pos.y<0 || b.pos.y>MapH) b.life=0;
        if(state!=State::Running) break;
    }
    bullets.erase(std::remove_if(bullets.begin(),bullets.end(),[](const Bullet& b){return b.life<=0;}),bullets.end());
}
void GameEngine::CollectDefeated() {
    for(const auto& e:enemies) if(e.hp<=0) {
        player.gold+=e.type==EnemyType::Boss?30:2;
        GainEXP(e.type==EnemyType::Boss?100:15);
    }
    enemies.erase(std::remove_if(enemies.begin(),enemies.end(),[](const Enemy& e){return e.hp<=0;}),enemies.end());
}
}
