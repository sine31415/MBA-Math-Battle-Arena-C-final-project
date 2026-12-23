#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
void GameEngine::UpdatePlayer(float dt,bool up,bool down,bool left,bool right) {
    player.cooldown=(std::max)(0.0f,player.cooldown-dt);
    player.invuln=(std::max)(0.0f,player.invuln-dt);
    attackFlash=(std::max)(0.0f,attackFlash-dt);
    player.sp=(std::min)(player.maxSP,player.sp+15*dt);
    Vec2 direction=Math::Unit({float(right)-float(left),float(down)-float(up)});
    Math::Move(player.pos,direction,player.speed*dt);
    Math::Bound(player.pos,PlayerRadius);
}
void GameEngine::DamagePlayer(int amount,bool ignoreInvulnerability) {
    if(state!=State::Running || amount<=0 || (!ignoreInvulnerability && player.invuln>0)) return;
    player.hp=(std::max)(0,player.hp-amount);
    if(!ignoreInvulnerability) player.invuln=0.65f;
    if(player.hp==0) { state=State::Lost; message="Game Over!"; }
}
void GameEngine::GainEXP(int amount) {
    player.exp+=amount;
    while(player.exp>=100) {
        player.exp-=100; ++player.level; player.atk+=5; player.maxHP+=10; player.maxSP+=5;
        player.hp=(std::min)(player.maxHP,player.hp+20);
        player.sp=(std::min)(player.maxSP,player.sp+10.0f);
    }
}
}
