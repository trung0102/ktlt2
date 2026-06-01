#include "eniesLobby.h"

/*
 * BattleContext
 */
BattleContext::BattleContext() {
    turnCount = 0;
    morale = 0;
    alarmLevel = 0;
    rescueProgress = 0;
    escapeProgress = 0;
    busterCallTimer = 0;
    mainGateDestroyed = false;
    robinRescued = false;
    bridgeOpened = false;
    battleEnded = false;
    resultCode = "";
    isStrawHatLowerHp = false;
}

void clampContext(BattleContext& context) {
    if (context.morale < 0) context.morale = 0;
    if (context.morale > 100) context.morale = 100;
    if (context.alarmLevel < 0) context.alarmLevel = 0;
    if (context.alarmLevel > 100) context.alarmLevel = 100;
    if (context.rescueProgress < 0) context.rescueProgress = 0;
    if (context.rescueProgress > 100) context.rescueProgress = 100;
    if (context.escapeProgress < 0) context.escapeProgress = 0;
    if (context.escapeProgress > 100) context.escapeProgress = 100;
    if (context.busterCallTimer < 0) context.busterCallTimer = 0;
}

void BattleContext::nextTurn() {
    turnCount += 1;
}

/*
 * Character
 */
Character::Character() {
    name = "";
    hp = 0;
    maxHp = 0;
    atk = 0;
    def = 0;
    speed = 0;
    energy = 0;
    alive = false;
    defeatedEnemyThisTurn = false;
}

Character::Character(string name, int hp, int atk, int def, int speed, int energy) {
    this->name = name;
    this->hp = hp;
    this->maxHp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    this->alive = (hp > 0);
    this->defeatedEnemyThisTurn = false;
}

Character::~Character() {
    // TODO: implement if needed
}

int Character::attack(Building* target, BattleContext& context) {
    return 0;
}

int Character::specialSkill(Building* target, BattleContext& context) {
    return 0;
}

void Character::endTurn(BattleContext& context) {
    return ;
}

void Character::receiveDamage(int damage) {
    this->hp -= damage;
    if (this->hp <= 0) {
        this->hp = 0;
        this->alive = false;
    }
}

bool Character::isAlive() const {
    return this->alive;
}

string Character::getName() const {
    return this->name;
}

int Character::getHP() const {
    return this->hp;
}

int Character::getEnergy() const {
    return this->energy;
}

int Character::getMaxHp() const {
    return this->maxHp;
}

int Character::getAtk() const {
    return this->atk;
}

int Character::getDef() const {
    return this->def;
}

int Character::getSpeed() const {
    return this->speed;
}

void Character::setDef(int def) {
    this->def = def;
}

void Character::setSpeed(int speed) {
    this->speed = speed;
}

void Character::heal(int amount) {
    if (!this->alive || !this->isStrawHat()) {
        return;
    }
    this->hp += amount;
    if (this->hp > this->maxHp) {
        this->hp = this->maxHp;
    }
}

bool Character::isStrawHat() const {
    return false;
}

bool Character::isCP9() const {
    return false;
}

/*
 * StrawHat
 */
StrawHat::StrawHat() : Character() {
    bounty = 0;
}

StrawHat::StrawHat(string name, int hp, int atk, int def,
                   int speed, int energy, long long bounty) 
    : Character(name, hp, atk, def, speed, energy) {
    this->bounty = bounty;
}

bool StrawHat::isStrawHat() const {
    return true;
}

string StrawHat::str() const {
    return "StrawHat[name=" + this->name 
        + ", hp=" + to_string(this->hp) 
        + ", atk=" + to_string(this->atk) 
        + ", def=" + to_string(this->def) 
        + ", speed=" + to_string(this->speed) 
        + ", energy=" + to_string(this->energy) 
        + ", bounty=" + to_string(this->bounty) + "]";
}
int StrawHat::attack(Character* target, BattleContext& context){
    return 0;
}
int StrawHat::specialSkill(Character* target, BattleContext& context){
    return 0;
}
/*
 * Luffy
 */
Luffy::Luffy(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Luffy::attack(Character* target, BattleContext& context) {
    double hpRatio = (double)this->hp / this->maxHp;
    int damage = this->atk;
    if (hpRatio > 0.5) {
        damage = this->atk;
    } else if (hpRatio > 0.3) {
        damage = ceil(this->atk * 115 / 100.0);
    } else {
        damage = ceil(this->atk * 130 / 100.0);
    }
    damage -= target->getDef();

    target->receiveDamage(damage);
    if (!target->isAlive()) {
        context.morale += 5;
        clampContext(context);
        this->defeatedEnemyThisTurn = true;
    }
    return damage;
}

int Luffy::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 20 || this->hp < ceil(this->maxHp * 0.15)) {
        return 0;
    }
    int damage = 2 * this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 20;
    
    int hpLoss = ceil(this->maxHp * 0.08);
    this->hp -= hpLoss;
    if (this->hp <= 0) {
        this->hp = 0;
        this->alive = false;
    }
    
    this->speed += 15;
    this->atk += 15;
    context.alarmLevel += 10;
    
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Luffy::attack(Building* target, BattleContext& context) {
    double hpRatio = (double)this->hp / this->maxHp;
    int damage = this->atk;
    if (hpRatio > 0.5) {
        damage = this->atk;
    } else if (hpRatio > 0.3) {
        damage = ceil(this->atk * 115 / 100.0);
    } else {
        damage = ceil(this->atk * 130 / 100.0);
    }
    target->receiveDamage(damage);
    return damage;
}

int Luffy::specialSkill(Building* target, BattleContext& context) {
    if (this->energy < 20 || this->hp < ceil(this->maxHp * 0.15)) {
        return 0;
    }
    int damage = 2 * this->atk;
    target->receiveDamage(damage);
    this->energy -= 20;
    int hpLoss = ceil(this->maxHp * 0.08);
    this->hp -= hpLoss;
    if (this->hp <= 0) {
        this->hp = 0;
        this->alive = false;
    }
    this->speed += 15;
    this->atk += 15;
    context.alarmLevel += 10;
    clampContext(context);
    return damage;
}

void Luffy::endTurn(BattleContext& context) {
    if (this->hp <= ceil(this->maxHp * 0.30)) {
        context.morale += 3;
    }
    if (this->defeatedEnemyThisTurn) {
        this->energy += 5;
        if (this->energy > 100) {
            this->energy = 100;
        }
    }
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * Zoro
 */
Zoro::Zoro(string name, int hp, int atk, int def,
           int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Zoro::attack(Character* target, BattleContext& context) {
    int damage = this->atk + ceil(this->def * 0.20);
    if (target->getHP() < 0.40 * target->getMaxHp()) {
        damage = ceil(damage * 1.15);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Zoro::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 15) {
        return 0;
    }
    int damage = ceil(this->atk * 2.20);
    if (target->getHP() < 0.50 * target->getMaxHp()) {
        damage = ceil(damage * 1.50);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 15;
    
    if (!target->isAlive()) {
        this->energy += 8;
        if (this->energy > 100) {
            this->energy = 100;
        }
        context.morale += 4;
        this->defeatedEnemyThisTurn = true;
    }
    clampContext(context);
    return damage;
}

int Zoro::attack(Building* target, BattleContext& context) {
    int damage = this->atk + ceil(this->def * 0.20);
    // if (target->getHP() < 0.40 * target->getMaxHP()) {
    //     damage = ceil(damage * 1.15);
    // }
    target->receiveDamage(damage);
    return damage;
}

int Zoro::specialSkill(Building* target, BattleContext& context) {
    if (this->energy < 15) {
        return 0;
    }
    int damage = ceil(this->atk * 2.20);
    // if (target->getHP() < 0.50 * target->getMaxHP()) {
    //     damage = ceil(damage * 1.50);
    // }
    target->receiveDamage(damage);
    this->energy -= 15;
    
    // if (target->isDestroyed()) {
    //     this->energy += 8;
    //     if (this->energy > 100) {
    //         this->energy = 100;
    //     }
    //     context.morale += 4;
    //     this->defeatedEnemyThisTurn = true;
    // }
    // clampContext(context);
    return damage;
}

void Zoro::endTurn(BattleContext& context) {
    if (this->defeatedEnemyThisTurn) {
        context.morale += 6;
        this->atk = ceil(this->atk * 1.05);
    }
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * Sanji
 */
Sanji::Sanji(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Sanji::attack(Character* target, BattleContext& context) {
    int damage = this->atk + ceil(this->speed * 0.50);
    if (target->getDef() < this->def) {
        damage = ceil(damage * 1.10);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Sanji::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 18) {
        return 0;
    }
    int damage = ceil(this->atk * 2.10);
    damage -= target->getDef();
    target->receiveDamage(damage);
    
    int reduction = (target->getName() == "Jabra" ? 12 : 8);
    int newDef = target->getDef() - reduction;
    if (newDef < 0) newDef = 0;
    target->setDef(newDef);
    
    this->energy -= 18;
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Sanji::attack(Building* target, BattleContext& context) {
    int damage = this->atk + ceil(this->speed * 0.50);
    target->receiveDamage(damage);
    return damage;
}

int Sanji::specialSkill(Building* target, BattleContext& context) {
    if (this->energy < 18) {
        return 0;
    }
    int damage = ceil(this->atk * 2.10);
    target->receiveDamage(damage);
    this->energy -= 18;
    return damage;
}

void Sanji::endTurn(BattleContext& context) {
    if (this->defeatedEnemyThisTurn) {
        context.morale += 8;
        this->atk = ceil(this->atk * 1.10);
    }
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * Nami
 */
Nami::Nami(string name, int hp, int atk, int def,
           int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Nami::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    int targetDef = ceil(target->getDef() * 0.70);
    damage -= targetDef;
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Nami::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 20) {
        return 0;
    }
    int damage = this->atk + 40;
    
    int newSpeed = target->getSpeed() - 10;
    if (newSpeed < 0) newSpeed = 0;
    target->setSpeed(newSpeed);
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 20;
    
    context.busterCallTimer += 1;
    context.alarmLevel -= 5;
    
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Nami::attack(Building* target, BattleContext& context) {
    int damage = ceil(this->atk * 0.50);
    target->receiveDamage(damage);
    return damage;
}

int Nami::specialSkill(Building* target, BattleContext& context) {
    if (this->energy < 20) {
        return 0;
    }
    int damage = ceil((this->atk + 40) * 1.50);
    target->receiveDamage(damage);
    this->energy -= 20;
    
    context.busterCallTimer += 1;
    context.alarmLevel -= 5;

    clampContext(context);
    return damage;
}

void Nami::endTurn(BattleContext& context) {
    if (this->defeatedEnemyThisTurn) {
        this->energy += 6;
        if (this->energy > 100) {
            this->energy = 100;
        }
    }
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * Chopper
 */
Chopper::Chopper(string name, int hp, int atk, int def,
                 int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Chopper::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Chopper::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 15) {
        return 0;
    }
    int healingAmount = 35 + ceil(this->atk * 0.50);
    target->heal(healingAmount);
    this->energy -= 15;
    if (target->getName() == "Luffy") {
        context.morale += 5;
    }
    clampContext(context);
    return healingAmount;
}

int Chopper::attack(Building* target, BattleContext& context) {
    int damage = this->atk;
    target->receiveDamage(damage);
    return damage;
}

void Chopper::endTurn(BattleContext& context) {
    this->defeatedEnemyThisTurn = false;
}

/*
 * Usopp
 */
Usopp::Usopp(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Usopp::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    if (target->getSpeed() < 50) {
        damage = ceil(this->atk * 1.20);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Usopp::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 16) {
        return 0;
    }
    int damage = ceil(this->atk * 0.80);
    int newSpeed = target->getSpeed() - 12;
    if (newSpeed < 0) newSpeed = 0;
    target->setSpeed(newSpeed);
    damage -= target->getDef();
    target->receiveDamage(damage);
    
    this->energy -= 16;
    context.escapeProgress += 8;
    
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Usopp::attack(Building* target, BattleContext& context) {
    int damage = ceil(this->atk * 0.50);
    target->receiveDamage(damage);
    return damage;
}

int Usopp::specialSkill(Building* target, BattleContext& context) {
    if (this->energy < 16) {
        return 0;
    }
    int damage = ceil(this->atk * 0.80);
    target->receiveDamage(damage);
    this->energy -= 16;
    context.escapeProgress += 8;
    clampContext(context);
    return damage;
}

void Usopp::endTurn(BattleContext& context) {
    context.morale += 10;
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * Franky
 */
Franky::Franky(string name, int hp, int atk, int def,
               int speed, int energy, long long bounty) 
    : StrawHat(name, hp, atk, def, speed, energy, bounty) {
}

int Franky::attack(Character* target, BattleContext& context) {
    int damage = this->atk + ceil(this->def * 0.30);
    if (target->isCP9()) {
        damage = ceil(damage * 1.10);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (!target->isAlive()) {
        this->defeatedEnemyThisTurn = true;
        if(target->isCP9()){
            context.morale += 5;
        }
    }
    clampContext(context);
    return damage;
}

int Franky::specialSkill(Character* target, BattleContext& context) {
    if (this->energy >= 30) {
        // Coup de Vent
        int damage = ceil(this->atk * 1.20);
        damage -= target->getDef();
        target->receiveDamage(damage);
        this->energy -= 30;
        if (!target->isAlive()) {
            this->defeatedEnemyThisTurn = true;
            if(target->isCP9()){
                context.morale += 5;
            }
        }
        clampContext(context);
        return damage;
    } else if (this->energy >= 20) {
        // Strong Right
        int damage = ceil(this->atk * 1.80);
        if (target->getName() == "Lucci") {
            damage = ceil(damage * 1.20);
        }
        int newSpeed = target->getSpeed() - 8;
        if (newSpeed < 0) newSpeed = 0;
        target->setSpeed(newSpeed);
        damage -= target->getDef();
        target->receiveDamage(damage);
        this->energy -= 20;
        if (!target->isAlive()) {
            this->defeatedEnemyThisTurn = true;
            if(target->isCP9()){
                context.morale += 5;
            }
        }
        clampContext(context);
        return damage;
    }
    return 0;
}

int Franky::attack(Building* target, BattleContext& context) {
    int damage = this->atk + ceil(this->def * 0.30);
    target->receiveDamage(damage);
    return damage;
}

int Franky::specialSkill(Building* target, BattleContext& context) {
    if (this->energy >= 30) {
        // Coup de Vent
        int damage = target->getHP();
        target->receiveDamage(damage);
        this->energy -= 30;
        clampContext(context);
        return damage;
    } else if (this->energy >= 20) {
        // Strong Right
        int damage = ceil(this->atk * 1.80);
        target->receiveDamage(damage);
        this->energy -= 20;
        clampContext(context);
        return damage;
    }
    return 0;
}

void Franky::endTurn(BattleContext& context) {
    if (this->hp > ceil(this->maxHp * 0.70)) {
        this->def += 5;
    }
    if (this->hp < ceil(this->maxHp * 0.30)) {
        this->atk = ceil(this->atk * 1.10);
    }
    this->defeatedEnemyThisTurn = false;
    clampContext(context);
}

/*
 * CP9Agent
 */
CP9Agent::CP9Agent() : Character() {
    doriki = 0;
}

CP9Agent::CP9Agent(string name, int hp, int atk, int def,
                   int speed, int energy, int doriki) 
    : Character(name, hp, atk, def, speed, energy) {
    this->doriki = doriki;
}

bool CP9Agent::isCP9() const {
    return true;
}

string CP9Agent::str() const {
    return "CP9[name=" + this->name 
        + ", hp=" + to_string(this->hp) 
        + ", atk=" + to_string(this->atk) 
        + ", def=" + to_string(this->def) 
        + ", speed=" + to_string(this->speed) 
        + ", energy=" + to_string(this->energy) 
        + ", doriki=" + to_string(this->doriki) + "]";
}
int CP9Agent::attack(Character* target, BattleContext& context){
    return 0;
}
int CP9Agent::specialSkill(Character* target, BattleContext& context){
    return 0;
}

/*
 * Lucci
 */
Lucci::Lucci(string name, int hp, int atk, int def,
             int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Lucci::attack(Character* target, BattleContext& context) {
    int damage = this->atk + ceil((double)this->doriki / 20.0);
    if (target->getHP() < ceil(target->getMaxHp() * 0.50)) {
        damage = ceil(damage * 1.20);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Lucci::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 25) {
        return 0;
    }
    int damage = ceil(this->atk * 2.80);
    int reduction = ceil(target->getDef() * 0.50);
    damage -= reduction;
    target->receiveDamage(damage);
    this->energy -= 25;
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 10;
    }
    clampContext(context);
    return damage;
}

void Lucci::endTurn(BattleContext& context) {
    if (this->hp < ceil(this->maxHp * 0.40)) {
        this->atk = ceil(this->atk * 1.05);
    }
}

/*
 * Kaku
 */
Kaku::Kaku(string name, int hp, int atk, int def,
           int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Kaku::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Kaku::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 20) {
        return 0;
    }
    this->energy -= 20;
    int totalDamage = 0;
    // 1st Hit: 120% atk
    if (target->isAlive()) {
        int damage1 = ceil(this->atk * 1.20);
        damage1 -= target->getDef();
        target->receiveDamage(damage1);
        totalDamage += damage1;
        if (target->isStrawHat() && !target->isAlive()) {
            context.morale -= 5;
        }
    } 
    // 2nd Hit: 100% atk
    if (target->isAlive()) {
        int damage2 = this->atk;
        damage2 -= target->getDef();
        target->receiveDamage(damage2);
        totalDamage += damage2;
        if (target->isStrawHat() && !target->isAlive()) {
            context.morale -= 5;
        }
    }  
    // 3rd Hit: 80% atk
    if (target->isAlive()) {
        int damage3 = ceil(this->atk * 0.80);
        damage3 -= target->getDef();
        target->receiveDamage(damage3);
        totalDamage += damage3;
        if (target->isStrawHat() && !target->isAlive()) {
            context.morale -= 5;
        }
    }
    clampContext(context);
    return totalDamage;
}

void Kaku::endTurn(BattleContext& context) {
    return;
}

/*
 * Jabra
 */
Jabra::Jabra(string name, int hp, int atk, int def,
             int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Jabra::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Jabra::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 18) {
        return 0;
    }
    int damage = ceil(this->atk * 1.50);
    if (this->hp < ceil(this->maxHp * 0.30)) {
        damage = ceil(damage * 1.25);
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 18;
    if (!target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

void Jabra::endTurn(BattleContext& context) {
    return;
}

/*
 * Blueno
 */
Blueno::Blueno(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Blueno::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Blueno::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 15) {
        return 0;
    }
    int damage = ceil(this->atk * 1.30);
    if (this->hp > ceil(this->maxHp * 0.50)) {
        damage += 20;
    } else {
        damage += 40;
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 15;
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

void Blueno::endTurn(BattleContext& context) {
    return;
}

/*
 * Kalifa
 */
Kalifa::Kalifa(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Kalifa::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Kalifa::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 18) {
        return 0;
    }
    int damage = ceil(this->atk * 1.40);
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 18;
    
    int moraleReduction = (target->getName() == "Nami" ? 12 : 8);
    context.morale -= moraleReduction;
    
    int newSpeed = target->getSpeed() - 6;
    if (newSpeed < 0) newSpeed = 0;
    target->setSpeed(newSpeed);
    
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

void Kalifa::endTurn(BattleContext& context) {
    return;
}

/*
 * Kumadori
 */
Kumadori::Kumadori(string name, int hp, int atk, int def,
                   int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Kumadori::attack(Character* target, BattleContext& context) {
    int damage = this->atk; 
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Kumadori::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 16) {
        return 0;
    }
    int damage = 30 + ceil(this->doriki / 10.0);
    if (this->hp < ceil(this->maxHp * 0.40)) {
        damage += 25;
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 16;
    
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

void Kumadori::endTurn(BattleContext& context) {
    return;
}

/*
 * Fukurou
 */
Fukurou::Fukurou(string name, int hp, int atk, int def,
                 int speed, int energy, int doriki) 
    : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
}

int Fukurou::attack(Character* target, BattleContext& context) {
    int damage = this->atk;
    damage -= target->getDef();
    target->receiveDamage(damage);
    if (target->isStrawHat() && !target->isAlive()) {
        context.morale -= 5;
    }
    clampContext(context);
    return damage;
}

int Fukurou::specialSkill(Character* target, BattleContext& context) {
    if (this->energy < 14) {
        return 0;
    }
    int damage = ceil(this->atk * 1.30);
    if(context.isStrawHatLowerHp){
        damage += 20;
    }
    damage -= target->getDef();
    target->receiveDamage(damage);
    this->energy -= 14;
    
    if (!target->isAlive()) {
        context.morale -= 6;
    }
    clampContext(context);
    return damage;
}

void Fukurou::endTurn(BattleContext& context) {
    return;
}

/*
 * Building
 */
Building::Building(string name, int hp) {
    this->name = name;
    this->hp = (hp > 0 ? hp : 0);
    this->maxHP = (hp > 0 ? hp : 0);
    this->destroyed = (hp <= 0);
}

Building::~Building() {
}

int Building::getHP() const {
    return this->hp;
}

int Building::getMaxHP() const {
    return this->maxHP;
}

string Building::getName() const {
    return this->name;
}

void Building::receiveDamage(int damage) {
    this->hp -= damage;
    if (this->hp <= 0) {
        this->hp = 0;
        this->destroyed = true;
    }
}

bool Building::isDestroyed() const {
    return this->destroyed;
}

void Building::onDestroyed(BattleContext& context) {
    return ;
}

string Building::str () const {
    return "Building [name=" + this->name + ", hp=" + to_string(this->hp) + "]";
}

/*
 * MainGate
 */
MainGate::MainGate(string name, int hp) : Building(name, hp) {}

int mainGateStartRescueProgress = 0;

void MainGate::applyEffect(BattleContext& context) {
    if (!this->destroyed) {
        context.rescueProgress = mainGateStartRescueProgress;
    }
}

void MainGate::onDestroyed(BattleContext& context) {
    context.mainGateDestroyed = true;
    context.rescueProgress += 20;
    context.morale += 5;
    clampContext(context);
}

/*
 * Courthouse
 */
Courthouse::Courthouse(string name, int hp) : Building(name, hp) {}

void Courthouse::applyEffect(BattleContext& context) {
    if (!this->destroyed) {
        context.alarmLevel += 5;
        clampContext(context);
    }
}

void Courthouse::onDestroyed(BattleContext& context) {
    context.alarmLevel -= 20;
    clampContext(context);
}

/*
 * TowerOfJustice
 */
TowerOfJustice::TowerOfJustice(string name, int hp) : Building(name, hp) {}

void TowerOfJustice::applyEffect(BattleContext& context) {
    if (context.mainGateDestroyed && !context.robinRescued) {
        context.rescueProgress += 5;
        if (context.rescueProgress >= 100) {
            context.rescueProgress = 100;
            context.robinRescued = true;
            context.morale += 10;
        }
        clampContext(context);
    }
}

/*
 * BridgeOfHesitation
 */
BridgeOfHesitation::BridgeOfHesitation(string name, int hp) : Building(name, hp) {}

void BridgeOfHesitation::applyEffect(BattleContext& context) {
    if (context.robinRescued) {
        context.bridgeOpened = true;
        context.escapeProgress += 5;
        clampContext(context);
    }
    if(context.escapeProgress >= 100){
        context.resultCode = "STRAW_HAT_WIN";
        context.battleEnded = true;
    }
}

/*
 * BusterCallShip
 */
BusterCallShip::BusterCallShip(string name, int hp) : Building(name, hp) {}

void BusterCallShip::applyEffect(BattleContext& context) {
    if (!this->destroyed) {
        context.busterCallTimer -= 1;
        if (context.busterCallTimer <= 0) {
            context.busterCallTimer = 0;
            context.battleEnded = true;
            context.resultCode = "BUSTER_CALL";
        }
        clampContext(context);
    }
}

void BusterCallShip::onDestroyed(BattleContext& context) {
    context.busterCallTimer += 3;
    clampContext(context);
}

/*
 * EniesLobbyBattle
 */
EniesLobbyBattle::EniesLobbyBattle(const string& filename) {
    strawHats    = new Character*[7];
    strawHatCount = 0;
    cp9Agents    = new Character*[7];
    cp9Count     = 0;
    buildings    = new Building*[5];
    buildingCount = 0;
    turnOrder    = nullptr;
    maxTurns     = 0;
    currentPlayer = nullptr;

    loadFromFile(filename);
    buildTurnOrder();
}

EniesLobbyBattle::~EniesLobbyBattle() {
    for (int i = 0; i < strawHatCount; i++) {
        delete strawHats[i];
    }
    delete[] strawHats;

    for (int i = 0; i < cp9Count; i++) {
        delete cp9Agents[i];
    }
    delete[] cp9Agents;

    for (int i = 0; i < buildingCount; i++) {
        delete buildings[i];
    }
    delete[] buildings;

    if(turnOrder == nullptr){
        return;
    }
    TurnNode* tail = turnOrder;
    while(tail->next != turnOrder){
        tail = tail->next;
    }
    tail->next = nullptr;

    TurnNode* curr = turnOrder;
    TurnNode* nextNode = nullptr;
    while (curr != nullptr) {
        nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    turnOrder = nullptr;
    currentPlayer = nullptr;
}

void EniesLobbyBattle::loadFromFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) return;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string keyword;
        iss >> keyword;

        if (keyword == "CONTEXT") {
            int morale, alarmLevel, rescueProgress, escapeProgress, busterCallTimer, mt;
            iss >> morale >> alarmLevel >> rescueProgress >> escapeProgress >> busterCallTimer >> mt;
            this->context.morale          = morale;
            this->context.alarmLevel      = alarmLevel;
            this->context.rescueProgress  = rescueProgress;
            this->context.escapeProgress  = escapeProgress;
            this->context.busterCallTimer = busterCallTimer;
            this->maxTurns                = mt;
            clampContext(this->context);

        } else if (keyword == "STRAW_HAT") {
            string name;
            int hp, atk, def, speed, energy;
            long long bounty;
            iss >> name >> hp >> atk >> def >> speed >> energy >> bounty;

            Character* character = nullptr;
            if(name == "Luffy")  
                character = new Luffy (name, hp, atk, def, speed, energy, bounty);
            else if(name == "Zoro")
                character = new Zoro  (name, hp, atk, def, speed, energy, bounty);
            else if(name == "Sanji")
                character = new Sanji (name, hp, atk, def, speed, energy, bounty);
            else if(name == "Nami")
                character = new Nami  (name, hp, atk, def, speed, energy, bounty);
            else if(name == "Chopper")
                character = new Chopper(name, hp, atk, def, speed, energy, bounty);
            else if(name == "Usopp")
                character = new Usopp (name, hp, atk, def, speed, energy, bounty);
            else if(name == "Franky")
                character = new Franky (name, hp, atk, def, speed, energy, bounty);
            else
                character = new StrawHat(name, hp, atk, def, speed, energy, bounty);

            if (character) this->addStrawHat(character);

        } else if (keyword == "CP9") {
            string name;
            int hp, atk, def, speed, energy, doriki;
            iss >> name >> hp >> atk >> def >> speed >> energy >> doriki;

            Character* character = nullptr;
            if(name == "Lucci")
                character = new Lucci   (name, hp, atk, def, speed, energy, doriki);
            else if(name == "Kaku")
                character = new Kaku    (name, hp, atk, def, speed, energy, doriki);
            else if(name == "Jabra")
                character = new Jabra   (name, hp, atk, def, speed, energy, doriki);
            else if(name == "Blueno")
                character = new Blueno  (name, hp, atk, def, speed, energy, doriki);
            else if(name == "Kalifa")
                character = new Kalifa  (name, hp, atk, def, speed, energy, doriki);
            else if(name == "Kumadori")
                character = new Kumadori(name, hp, atk, def, speed, energy, doriki);
            else if(name == "Fukurou")
                character = new Fukurou (name, hp, atk, def, speed, energy, doriki);
            else
                character = new CP9Agent(name, hp, atk, def, speed, energy, doriki);

            if (character) this->addCP9Agent(character);

        } else if (keyword == "BUILDING") {
            string name;
            int hp;
            iss >> name >> hp;

            Building* building = nullptr;
            if(name == "MainGate")
                building = new MainGate(name, hp);
            else if(name == "Courthouse")
                building = new Courthouse(name, hp);
            else if(name == "TowerOfJustice")
                building = new TowerOfJustice(name, hp);
            else if(name == "BridgeOfHesitation")
                building = new BridgeOfHesitation(name, hp);
            else if(name == "BusterCallShip")
                building = new BusterCallShip(name, hp);

            if (building) addBuilding(building);
        }
    }
    fin.close();
}

void EniesLobbyBattle::addStrawHat(Character* character) {
    if (strawHatCount < 7) {
        strawHats[strawHatCount++] = character;
    }
}

void EniesLobbyBattle::addCP9Agent(Character* character) {
    if (cp9Count < 7) {
        cp9Agents[cp9Count++] = character;
    }
}

void EniesLobbyBattle::addBuilding(Building* building) {
    if (buildingCount < 5) {
        buildings[buildingCount++] = building;
    }
}

void insertTail(TurnNode*& turnOrder, Character* character) {
    TurnNode* newNode = new TurnNode();
    newNode->data = character;
    newNode->next = nullptr;

    if (turnOrder == nullptr) {
        turnOrder = newNode;
    } else {
        TurnNode* tail = turnOrder;
        while (tail->next) tail = tail->next;
        tail->next = newNode;
    }
}

void EniesLobbyBattle::buildTurnOrder() {
    int total = strawHatCount + cp9Count;

    Character** all = new Character*[total];

    for (int i = 0; i < strawHatCount; i++) 
        all[i] = strawHats[i];
    for (int i = 0; i < cp9Count; i++) 
        all[strawHatCount + i] = cp9Agents[i];

    turnOrder = nullptr;

    for (int i = 0; i < total; i++) {
        insertTail(turnOrder, all[i]);
    }
    TurnNode* temp = turnOrder;

    while(temp->next != nullptr){
        temp = temp->next;
    }
    temp->next = turnOrder;
    currentPlayer = turnOrder;
    delete[] all;
}

void EniesLobbyBattle::printTurnOrder() {
    TurnNode* temp = turnOrder;
    do {
        cout << temp->data->str() << endl;
        temp = temp->next;
    }while (temp != turnOrder); 
}

void EniesLobbyBattle::runBattle() {
    while (!context.battleEnded && context.turnCount < maxTurns) {
        if (turnOrder == nullptr) break;

        // a) Lấy nhân vật ra khỏi vòng
        Character* actor = currentPlayer->data;
        
        currentPlayer = currentPlayer->next;
        // b) Nếu nhân vật đã bị hạ, bỏ qua lượt
        if(!actor->isAlive()){
            continue;
        }
        // c) Execute turn
        processTurn(actor);

        processBuildings();

        context.nextTurn();

        checkEndCondition();
    }

    if (!context.battleEnded) {
        checkEndCondition();
    }
}

static Building* findMainGate(Building** buildings, int buildingCount) {
    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i]->getName() == "MainGate" && !buildings[i]->isDestroyed())
            return buildings[i];
    }
    return nullptr;
}

static Building* findCourthouse(Building** buildings, int buildingCount) {
    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i]->getName() == "Courthouse" && !buildings[i]->isDestroyed())
            return buildings[i];
    }
    return nullptr;
}

static Building* findBusterCallShip(Building** buildings, int buildingCount) {
    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i]->getName() == "BusterCallShip" && !buildings[i]->isDestroyed())
            return buildings[i];
    }
    return nullptr;
}

static Building* findBridgeOfHesitation(Building** buildings, int buildingCount) {
    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i]->getName() == "BridgeOfHesitation" && !buildings[i]->isDestroyed())
            return buildings[i];
    }
    return nullptr;
}

void EniesLobbyBattle::processTurn(Character* character) {
    if (character->isStrawHat()) {
        bool isChopper = (character->getName() == "Chopper");
        // Chopper dùng skill hồi máu cho đồng đội
        if (isChopper && character->getEnergy() >= 15) {
            Character* healTarget = nullptr;
            for (int i = 0; i < strawHatCount; i++) {
                if (!strawHats[i]->isAlive()) continue;
                if (healTarget == nullptr || strawHats[i]->getHP() < healTarget->getHP()) {
                    healTarget = strawHats[i];
                }
            }
            if (healTarget) {
                character->specialSkill(healTarget, context);
            }
            character->endTurn(context);
            return;
        }
        // Các thành viên khác
        Building* mainGate   = findMainGate(buildings, buildingCount);
        Building* courthouse = findCourthouse(buildings, buildingCount);
        Building* busterCallShip = findBusterCallShip(buildings, buildingCount);
        Building* bridgeOfHesitation = findBridgeOfHesitation(buildings, buildingCount);

        if (mainGate != nullptr) {
            // Tấn công MainGate
            bool prevDestroyed = mainGate->isDestroyed();
            
            int damage = character->specialSkill(mainGate, context);
            if (damage == 0) {
                character->attack(mainGate, context);
            }
            
            if (!prevDestroyed && mainGate->isDestroyed()) {
                mainGate->onDestroyed(context);
                clampContext(context);
            }
        } else if (context.alarmLevel >= 50 && courthouse != nullptr) {
            // Tấn công Courthouse
            bool prevDestroyed = courthouse->isDestroyed();
            int damage = character->specialSkill(courthouse, context);
            if (damage == 0) {
                character->attack(courthouse, context);
            }
            if (!prevDestroyed && courthouse->isDestroyed()) {
                courthouse->onDestroyed(context);
                clampContext(context);
            }
        } else if(context.busterCallTimer <= 5 && busterCallShip != nullptr){
            bool prevDestroyed = busterCallShip->isDestroyed();
            int damage = character->specialSkill(busterCallShip, context);
            if (damage == 0) {
                character->attack(busterCallShip, context);
            }
            if (!prevDestroyed && busterCallShip->isDestroyed()) {
                busterCallShip->onDestroyed(context);
                clampContext(context);
            }
        } else if(context.robinRescued && bridgeOfHesitation != nullptr) {
            bool prevDestroyed = bridgeOfHesitation->isDestroyed();
            int damage = character->specialSkill(bridgeOfHesitation, context);
            if (damage == 0) {
                character->attack(bridgeOfHesitation, context);
            }
            if (!prevDestroyed && bridgeOfHesitation->isDestroyed()) {
                bridgeOfHesitation->onDestroyed(context);
                clampContext(context);
            }
        } else {
            Character* target = nullptr;
            for (int i = 0; i < cp9Count; i++) {
                if (!cp9Agents[i]->isAlive()) continue;
                target = cp9Agents[i];
                break;
            }
            if (target) {
                int damage = character->specialSkill(target, context);
                if (damage == 0) {
                    character->attack(target, context);
                }
            }
        }

        character->endTurn(context);

    } else if (character->isCP9()) {
        Character* target = nullptr;
        int lowerHp = 0;
        for (int i = 0; i < strawHatCount; i++) {
            if (!strawHats[i]->isAlive()) continue;
            if(!target) {
                target = strawHats[i];
                lowerHp = target->getHP();
            }else{
                if(strawHats[i]->getHP() < lowerHp){
                    lowerHp = strawHats[i]->getHP();
                }
            }
        }
        if (target) {
            if(lowerHp == target->getHP()){
                context.isStrawHatLowerHp = true;
            }
            int damage = character->specialSkill(target, context);
            if (damage == 0) {
                character->attack(target, context);
            }
            context.isStrawHatLowerHp = false;
        }
        character->endTurn(context);
    }
    clampContext(context);
}

void EniesLobbyBattle::processBuildings() {
    for (int i = 0; i < buildingCount; i++) {
        if (!buildings[i]->isDestroyed()) {
            buildings[i]->applyEffect(context);
        }
        clampContext(context);
    }
}

void EniesLobbyBattle::checkEndCondition() {
    // Priority 1: Robin rescued AND escape >= 100
    if (context.robinRescued && context.escapeProgress >= 100) {
        context.resultCode  = "STRAW_HAT_WIN";
        context.battleEnded = true;
        return;
    }
    // Priority 2: busterCallTimer <= 0
    if (context.busterCallTimer <= 0) {
        context.resultCode  = "BUSTER_CALL";
        context.battleEnded = true;
        return;
    }
    // Priority 3: all StrawHats dead
    bool allShDead = true;
    for (int i = 0; i < strawHatCount; i++) {
        if (strawHats[i]->isAlive()) { allShDead = false; break; }
    }
    if (allShDead) {
        context.resultCode  = "CP9_WIN";
        context.battleEnded = true;
        return;
    }
    // Priority 4: all CP9 dead
    bool allCp9Dead = true;
    for (int i = 0; i < cp9Count; i++) {
        if (cp9Agents[i]->isAlive()) { allCp9Dead = false; break; }
    }
    if (allCp9Dead) {
        context.resultCode  = "STRAW_HAT_WIN_BY_DEFEAT_CP9";
        context.battleEnded = true;
        return;
    }
    // Priority 5: turn count >= maxTurns
    if (context.turnCount >= maxTurns) {
        context.resultCode  = "TIME_OUT";
        context.battleEnded = true;
        return;
    }
}

string EniesLobbyBattle::getResult() const {
    return context.resultCode
        + " " + to_string(context.turnCount)
        + " " + to_string(context.morale)
        + " " + to_string(context.alarmLevel)
        + " " + to_string(context.rescueProgress)
        + " " + to_string(context.escapeProgress)
        + " " + to_string(context.busterCallTimer);
}