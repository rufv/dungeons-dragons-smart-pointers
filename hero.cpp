#include "hero.h"
#include "hero_info.h"
#include "monster.h"
#include "campaign.h"
#include <string>
#include <cstdlib>
#include <map>
#include <set>
#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace std;

unsigned Hero::next_id = 0;

Hero::Hero(string name, Hero_Class hero_class, Hero_Species hero_species, unsigned max_hp, const map<string,unsigned>& abilities)
 : name(name), hero_class(hero_class), hero_species(hero_species), max_hp(max_hp), current_hp(max_hp), abilities(abilities) 
 {
    if (this->name.empty())
        throw runtime_error {"Name cannot be empty"};
    if (max_hp == 0)
        throw runtime_error {"MaxHP is 0"};
    
    const string keys[6] = { "Strength", "Dexterity", "Constitution", "Intelligence", "Wisdom", "Charisma" };

    if (abilities.size() != 6)
        throw runtime_error{"Abilities must contain exactly 6 values"};

    for (const auto& key : keys) {
        auto it = abilities.find(key);
        if (it == abilities.end()) //if not found
            throw runtime_error {"missing ability" + key};
        if (it->second == 0 || it->second >= 21)
            throw runtime_error {"this ability is too big/small:" + key};
    }

    this->abilities = abilities;
    id = next_id++;
 }

 unsigned Hero::level_up() {
    if (level < 20)
      ++level;
    return level;
  }

 bool Hero::fight(Monster& m) {
    if (current_hp == 0) return false;

    while (true) {
        unsigned max_ability = 0;
        for (const auto& [key, val] : abilities)
            max_ability = max(max_ability, val);

        unsigned dmg = level * max_ability; //damage that Hero brings
        m.take_damage(dmg);
        if (m.is_dead()) return true; 

        unsigned atk = m.get_attack();
        if (atk > current_hp)
            current_hp = 0;
        else
            current_hp -= atk;

        if (current_hp == 0)
            return false;
    }
  }

 std::ostream& Hero::print(std::ostream& o) const {
    o << "[" << id << ", " << name << ", (" 
      << hero_class << ", " << hero_species << ", " << level << "), {";

    bool first = true;
    for (const auto& ability : abilities) {
        if (!first) o << ", "; 
        o << ability.second;
        first = false;
    }

    o << "}, (" << current_hp << "/" << max_hp << ") HP]"; 
    print_campaign_log(o);
    return o;
}

//Addition
void Hero::leave_campaign() {
    if (auto c = active_campaign.lock()) {
        c->remove_hero(id); 
        active_campaign.reset();
    }
}

bool Hero::is_in_campaign() const {
    return !active_campaign.expired();
}

void Hero::log_campaign_result(const string& campaign_name, unsigned gained_levels) {
    campaign_log[campaign_name] += gained_levels;
}

const map<string, unsigned>& Hero::get_campaign_log() const {
    return campaign_log;
}

void Hero::print_campaign_log(ostream& o) const {
    o << " Logbook for " << name << ": ";
     if (campaign_log.empty()) {
        o << "[]";
        return;
    }

    o << "{";
    bool first = true;
    for (const auto& [name, levels] : campaign_log) {
        if (!first) o << ", ";
        first = false;
        o << name << ": +" << levels << " Level(s)";
    }
    o << "}";
}

void Hero::set_campaign(std::shared_ptr<Campaign> campaign) {
    active_campaign = campaign;
}


  ostream& operator<<(ostream& o, const Hero& obj) {
    return obj.print(o);
    }