#include "monster.h"
#include <stdexcept>

Monster::Monster(const std::string& name, unsigned health, unsigned attack)
: name(name), health(health), attack(attack) {
    if (this->name.empty())
        throw std::runtime_error{"Monster name is empty"};
    if (this->health == 0)
        throw std::runtime_error {"Health is zero"};
    if (this->attack == 0)
        throw std::runtime_error{"Attack is zero"};
}

void Monster::take_damage(unsigned dmg) {
     unsigned real_damage = calculate_damage(dmg);
    if (real_damage > this->health)
        this->health = 0;
    else
        this->health -= real_damage;
}

bool Monster::is_dead() const {
    return this->health == 0;
}

std::ostream& Monster::print(std::ostream& o) const {
    o << "[" << name << ", " << health << " HP, " << attack << " ATK" << additional_information() << "]";
    return o;
}


std::ostream& operator<<(std::ostream& o, const Monster& h) {
    return h.print(o);
}

//Elite_Monster
Elite_Monster::Elite_Monster(const std::string& name, unsigned health, unsigned attack, unsigned defense)
: Monster(name, health, attack), defense(defense){
    if (defense == 0)
        throw std::runtime_error{"Defense cannot be zero"};
}

unsigned Elite_Monster::calculate_damage(unsigned dmg) const {
    if (dmg > defense)
        return dmg - defense; 
    return 0; 
}

std::string Elite_Monster::additional_information() const {
    return ", " + std::to_string(defense) + " DEF";
}


//Standard_Monster
Standard_Monster::Standard_Monster(const std::string& name, unsigned health, unsigned attack)
: Monster(name, health, attack) {}

unsigned Standard_Monster::calculate_damage(unsigned dmg) const {
    return dmg; //standard damage 
}

std::string Standard_Monster::additional_information() const {
    return "";
}