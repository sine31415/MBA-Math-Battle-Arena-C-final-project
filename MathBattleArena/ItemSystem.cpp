#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

#include <stdexcept>
namespace MBA {
void GameEngine::GenerateItems() {
    auto valid=[&](Vec2 p) {
        if(Math::Dist(p,player.pos)<=90 || Math::Dist(p,shop)<=65) return false;
        for(const auto* items:{&coins,&traps,&chests})
            for(const auto& item:*items) if(Math::Dist(p,item.pos)<42) return false;
        return true;
    };
    auto add=[&](std::vector<Item>& items,int count) {
        for(int i=0;i<count;++i) {
            Vec2 p; bool ok=false;
            for(int tries=0;tries<500 && !ok;++tries) { p=RandomPosition(); ok=valid(p); }
            // Deterministic fallback rather than placing overlapping items.
            for(int y=40;y<=MapH-40 && !ok;y+=45)
                for(int x=40;x<=MapW-40 && !ok;x+=45) { p={float(x),float(y)}; ok=valid(p); }
            if(!ok) throw std::runtime_error("No space for map item");
            items.push_back({p,true,-1});
        }
    };
    add(coins,10); add(traps,3); add(chests,3);
}
void GameEngine::UpdateItems() {
    for(auto& c:coins) if(c.active && Math::Dist(c.pos,player.pos)<24) { c.active=false; player.gold+=5; }
    for(auto& t:traps) if(t.active && Math::Dist(t.pos,player.pos)<25 && player.invuln<=0) {
        t.active=false; DamagePlayer(12);
        if(state!=State::Running) return;
        message="Trap! -12 HP.";
    }
}
}
