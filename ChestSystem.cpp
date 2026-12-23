#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
void GameEngine::InitializeQuestions() {
    questions={
        {"What is d/dx (x^3)?",{"x^2","3x^2","3x","x^3/3"},1},
        {"Evaluate integral_0^1 2x dx.",{"0","2","1","1/2"},2},
        {"What is lim(x->0) sin(x)/x?",{"1","0","Infinity","Does not exist"},0},
        {"What is d/dx [ln(x)] for x>0?",{"ln(x)/x","x","1/x","1"},2},
        {"Evaluate integral_0^pi sin(x) dx.",{"0","2","pi","-2"},1},
        {"What is d/dx [exp(2x)]?",{"exp(2x)","2x exp(2x)","2 exp(x)","2 exp(2x)"},3},
        {"What is lim(x->0) (1-cos(x))/x^2?",{"1/2","1","0","2"},0},
        {"What is d/dx [x cos(x)]?",{"-x sin(x)","cos(x)-x sin(x)","cos(x)+x sin(x)","cos(x)"},1},
        {"Evaluate integral_1^e (1/x) dx.",{"e-1","0","1","e"},2}
    };
}
void GameEngine::AssignChestQuestions() {
    std::vector<int> indices;
    for(int i=0;i<int(questions.size());++i) indices.push_back(i);
    std::shuffle(indices.begin(),indices.end(),rng);
    for(int i=0;i<int(chests.size());++i) chests[i].questionIndex=indices.at(i);
}
const Question& GameEngine::GetQuestion(int chestIndex) const {
    return questions.at(chests.at(chestIndex).questionIndex);
}
void GameEngine::AnswerChest(int index,int answer) {
    if(state!=State::Running || index<0 || index>=int(chests.size()) || !chests[index].active || Math::Dist(player.pos,chests[index].pos)>=InteractionRange) return;
    const Question& q=GetQuestion(index);
    if(answer<0 || answer>=int(q.choices.size())) return;
    chests[index].active=false;
    if(answer!=q.correct) {
        DamagePlayer(10,true);
        if(state==State::Running) message="Incorrect! -10 HP. Correct: "+q.choices[q.correct];
        return;
    }
    player.gold+=20; GainEXP(40);
    // Keep the original common reward, plus different bonuses for each chest.
    player.hp=(std::min)(player.maxHP,player.hp+15);
    message="Correct! +20 gold, +40 EXP, +15 HP.";
    if(index==1) { player.atk+=5; message+=" +5 ATK."; }
    if(index==2) {
        if(WeaponLevel()<MaxWeaponLevel) { ++player.weaponLevels[static_cast<int>(player.weapon)]; message+=" Weapon +1 Lv."; }
        else { player.gold+=15; message+=" Max weapon: +15 gold."; }
    }
}
}
