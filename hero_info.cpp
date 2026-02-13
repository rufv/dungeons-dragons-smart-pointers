#include "hero_info.h"

std::ostream& operator<<(std::ostream& o, Hero_Class m) {
    switch (m) {
        case Hero_Class::BARBARIAN: return o << "Barbarian";
        case Hero_Class::BARD: return o << "Bard";
        case Hero_Class::CLERIC: return o << "Cleric";
        case Hero_Class::DRUID: return o << "Druid";
        case Hero_Class::FIGHTER: return o << "Fighter";
        case Hero_Class::MONK: return o << "Monk";
        case Hero_Class::PALADIN: return o << "Paladin";
        case Hero_Class::RANGER: return o << "Ranger";
        case Hero_Class::ROGUE: return o << "Rogue";
        case Hero_Class::SORCERER: return o << "Sorcerer";
        case Hero_Class::WARLOCK: return o << "Warlock";
        case Hero_Class::WIZARD: return o << "Wizard";
        default: return o << "Unknown Hero_Class";
    }
    return o;
}

std::ostream& operator<<(std::ostream& o, Hero_Species m) {
    switch (m) {
        case Hero_Species::DRAGONBORN: return o << "Dragonborn";
        case Hero_Species::DWARF: return o << "Dwarf";
        case Hero_Species::ELF: return o << "Elf";
        case Hero_Species::GNOME: return o << "Gnome";
        case Hero_Species::AASIMAR: return o << "Aasimar";
        case Hero_Species::HALFLING: return o << "Halfling";
        case Hero_Species::ORC: return o << "Orc";
        case Hero_Species::GOLIATH: return o << "Goliath";
        case Hero_Species::HUMAN: return o << "Human";
        case Hero_Species::TIEFLING: return o << "Tiefling";
        default: return o << "Unknown Hero_Species";
    }
    return o;
}