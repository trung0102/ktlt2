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
    int actualDmg = damage - this->def;
    if (actualDmg <= 0) {
        return;
    }
    this->hp -= actualDmg;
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
    return "StrawHat [name=" + this->name 
        + ", hp=" + to_string(this->hp) 
        + ", atk=" + to_string(this->atk) 
        + ", def=" + to_string(this->def) 
        + ", speed=" + to_string(this->speed) 
        + ", energy=" + to_string(this->energy) 
        + ", bounty=" + to_string(this->bounty) + "]";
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
    int damage = this->atk + ceil(target->getDef() * 0.30);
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
    return "CP9 [name=" + this->name 
        + ", hp=" + to_string(this->hp) 
        + ", atk=" + to_string(this->atk) 
        + ", def=" + to_string(this->def) 
        + ", speed=" + to_string(this->speed) 
        + ", energy=" + to_string(this->energy) 
        + ", doriki=" + to_string(this->doriki) + "]";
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
    int damage = ceil(this->atk * 2.80) + ceil(target->getDef() * 0.50);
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
        target->receiveDamage(damage1);
        totalDamage += damage1;
        if (target->isStrawHat() && !target->isAlive()) {
            context.morale -= 5;
        }
    } 
    // 2nd Hit: 100% atk
    if (target->isAlive()) {
        int damage2 = this->atk;
        target->receiveDamage(damage2);
        totalDamage += damage2;
        if (target->isStrawHat() && !target->isAlive()) {
            context.morale -= 5;
        }
    }  
    // 3rd Hit: 80% atk
    if (target->isAlive()) {
        int damage3 = ceil(this->atk * 0.80);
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
             int speed, int energy, int doriki) {
    // TODO: implement
}

int Jabra::attack(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

int Jabra::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

void Jabra::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Blueno
 */
Blueno::Blueno(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) {
    // TODO: implement 
}

int Blueno::attack(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

int Blueno::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

void Blueno::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Kalifa
 */
Kalifa::Kalifa(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) {
    // TODO: implement
}

int Kalifa::attack(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

int Kalifa::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

void Kalifa::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Kumadori
 */
Kumadori::Kumadori(string name, int hp, int atk, int def,
                   int speed, int energy, int doriki) {
    // TODO: implement
}

int Kumadori::attack(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

int Kumadori::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

void Kumadori::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Fukurou
 */
Fukurou::Fukurou(string name, int hp, int atk, int def,
                 int speed, int energy, int doriki) {
    // TODO: implement
}

int Fukurou::attack(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

int Fukurou::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    return 0;
}

void Fukurou::endTurn(BattleContext& context) {
    // TODO: implement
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

void MainGate::applyEffect(BattleContext& context) {
    // TODO: implement
}

void MainGate::onDestroyed(BattleContext& context) {
    // TODO: implement
}

/*
 * Courthouse
 */
Courthouse::Courthouse(string name, int hp) : Building(name, hp) {}

void Courthouse::applyEffect(BattleContext& context) {
    // TODO: implement
}

void Courthouse::onDestroyed(BattleContext& context) {
    // TODO: implement
}

/*
 * TowerOfJustice
 */
TowerOfJustice::TowerOfJustice(string name, int hp) : Building(name, hp) {}

void TowerOfJustice::applyEffect(BattleContext& context) {
    // TODO: implement
}

/*
 * BridgeOfHesitation
 */
BridgeOfHesitation::BridgeOfHesitation(string name, int hp) : Building(name, hp) {}

void BridgeOfHesitation::applyEffect(BattleContext& context) {
    // TODO: implement
}

/*
 * BusterCallShip
 */
BusterCallShip::BusterCallShip(string name, int hp) : Building(name, hp) {}

void BusterCallShip::applyEffect(BattleContext& context) {
    // TODO: implement
}

void BusterCallShip::onDestroyed(BattleContext& context) {
    // TODO: implement
}

/*
 * EniesLobbyBattle
 */
EniesLobbyBattle::EniesLobbyBattle(const string& filename) {
    // TODO: implement
}

EniesLobbyBattle::~EniesLobbyBattle() {
    // TODO: implement
}

void EniesLobbyBattle::loadFromFile(const string& filename) {
    // TODO: implement
}

void EniesLobbyBattle::addStrawHat(Character* character) {
    // TODO: implement
}

void EniesLobbyBattle::addCP9Agent(Character* character) {
    // TODO: implement
}

void EniesLobbyBattle::addBuilding(Building* building) {
    // TODO: implement
}

void EniesLobbyBattle::buildTurnOrder() {
    // TODO: implement
}

void EniesLobbyBattle::runBattle() {
    // TODO: implement
}

void EniesLobbyBattle::processTurn(Character* character) {
    // TODO: implement
}

void EniesLobbyBattle::processBuildings() {
    // TODO: implement
}

void EniesLobbyBattle::checkEndCondition() {
    // TODO: implement
}

string EniesLobbyBattle::getResult() const {
    // TODO: implement
    return "";
}