#ifndef HERO_INFO_H
#define HERO_INFO_H
#include <iostream>

enum class Hero_Class{ BARBARIAN, BARD, CLERIC, DRUID, FIGHTER, MONK, PALADIN, RANGER, ROGUE, SORCERER, WARLOCK, WIZARD};
enum class Hero_Species{ DRAGONBORN, DWARF, ELF, GNOME, AASIMAR, HALFLING, ORC, GOLIATH, HUMAN, TIEFLING};

std::ostream& operator<<(std::ostream& o, Hero_Class m);
std::ostream& operator<<(std::ostream& o, Hero_Species m);

#endif
