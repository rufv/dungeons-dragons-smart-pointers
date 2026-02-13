#include<iostream>
#include<string>
#include<memory> 
#include<map>
#include<vector>
#include <utility> 
#include <algorithm> 
#include"hero.h"
#include"campaign.h"
#include "monster.h"

Campaign::Campaign(std::string name, unsigned min_level)
    : name(name), min_level(min_level) {
    if (this->name.empty()) {
        throw std::runtime_error("Campaign name cannot be empty.");
    }
    if (min_level == 0) {
        throw std::runtime_error("Minimum level must be greater than 0.");
    }
}

void Campaign::add_hero(std::shared_ptr<Hero> h) {
    if (!h) {
        throw std::runtime_error("Hero pointer is null.");
    }
    if (h->get_level() < min_level) {
        throw std::runtime_error("Hero level too low for campaign.");
    }
    unsigned id = h->get_id();
    if (heroes.count(id) > 0) {
        throw std::runtime_error("Hero is already in campaign.");
    }
    if (h->is_in_campaign()) {
        h->leave_campaign();
    }
    
    h->set_campaign(shared_from_this());
    heroes[id] = h;
}

void Campaign::encounter_monster(unsigned id, Monster& m) {
    auto it = heroes.find(id); 
    if (it != heroes.end()) {
        auto hero_ptr = it->second.lock(); 
        if (hero_ptr && hero_ptr->get_current_hp() > 0) {
            unsigned old_level = hero_ptr->get_level();
            bool won = hero_ptr->fight(m);
            if (won) {
                unsigned new_level = hero_ptr->level_up();
                if (new_level > old_level) {
                    hero_ptr->log_campaign_result(name, new_level - old_level);
                }
            }
        }
    }
}

unsigned Campaign::remove_dead_and_expired() {
    unsigned removed = 0;
    for (auto it = heroes.begin(); it != heroes.end(); ) {
        std::shared_ptr<Hero> hero = it->second.lock(); 
        if (!hero || hero->get_current_hp() == 0) {
            it = heroes.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

std::ostream& Campaign::print(std::ostream& o) const {
    o << "[" << name << " Campaign, Min_Level " << min_level << ", {";
    bool first = true;
    for (const auto& [id, wptr] : heroes) {
        auto sptr = wptr.lock();
        if (sptr) {
            if (!first) o << ", ";
            o << *sptr;
            first = false;
        }
    }
    o << "}]";
    return o;
}

void Campaign::remove_hero(unsigned id) {
    heroes.erase(id);
}


std::ostream& operator<<(std::ostream& o, const Campaign& p) {
    return p.print(o);
}
