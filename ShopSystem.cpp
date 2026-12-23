#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
std::vector<ShopProduct> GameEngine::GetShopProducts() const {
    return {
        {ShopOption::Heal,"Restore 35 HP",10,player.hp<player.maxHP},
        {ShopOption::BuyStaff,"Magic Staff",25,!player.staffOwned},
        {ShopOption::BuyGreatSword,"Great Sword",35,!player.greatOwned},
        {ShopOption::RestoreSP,"Restore 50 SP",8,player.sp<player.maxSP},
        {ShopOption::UpgradeWeapon,std::string("Upgrade ")+WeaponName(),15*WeaponLevel(),WeaponLevel()<MaxWeaponLevel},
        {ShopOption::AttackBuff,"Permanent ATK +5",20,true},
        {ShopOption::SpeedBuff,"Permanent Speed +10",15,player.speed<245.0f}
    };
}
void GameEngine::Buy(int option) {
    if(state!=State::Running || Math::Dist(player.pos,shop)>=InteractionRange) return;
    auto products=GetShopProducts();
    if(option<0 || option>=int(products.size())) return;
    const auto& product=products[option];
    if(!product.available) { message="Item unavailable (owned, full or max level)."; return; }
    if(player.gold<product.price) { message="Not enough gold!"; return; }
    player.gold-=product.price;
    switch(product.option) {
    case ShopOption::Heal: player.hp=(std::min)(player.maxHP,player.hp+35); break;
    case ShopOption::BuyStaff: player.staffOwned=true; player.weapon=Weapon::MagicStaff; break;
    case ShopOption::BuyGreatSword: player.greatOwned=true; player.weapon=Weapon::GreatSword; break;
    case ShopOption::RestoreSP: player.sp=(std::min)(player.maxSP,player.sp+50.0f); break;
    case ShopOption::UpgradeWeapon: ++player.weaponLevels[static_cast<int>(player.weapon)]; break;
    case ShopOption::AttackBuff: player.atk+=5; break;
    case ShopOption::SpeedBuff: player.speed=(std::min)(245.0f,player.speed+10.0f); break;
    }
    message="Purchased: "+product.name+".";
}
}
