#ifndef PLAYER_H
#define PLAYER_H

#include "campaign.h"
#include "hero_info.h"
#include <string>
#include <memory>
#include <iostream>
#include <map>
#include <cstdlib>

class Hero;

class Player {
private:
    std::string first_name;
    std::string last_name;
    std::map<unsigned, std::shared_ptr<Hero>> heroes; 
    std::shared_ptr<Campaign> campaign;


public:
    Player(const std::string& first_name, const std::string& last_name);
    unsigned create_hero(const std::string& name, Hero_Class hero_class, Hero_Species hero_species, unsigned max_hp, const std::map<std::string, unsigned>& abilities);
    void create_campaign(std::string name, unsigned min_level, unsigned id);
    void join_friends_campaign(Player& pfriend, unsigned id);
    void transfer_campaign(Player& pfriend);
    unsigned remove_dead();
    void campaign_encounter_monster(unsigned id, Monster& m); //to test remove_dead()
    std::ostream& print_campaign(std::ostream& o) const; //campaign info

    std::ostream& print(std::ostream& o) const; //player info

    //Getters
    std::shared_ptr<Hero> get_hero(unsigned id) const {
        auto it = heroes.find(id);
        if (it == heroes.end()) throw std::runtime_error("Hero not found");
        return it->second;
    }

    Campaign* get_campaign() const {
        return campaign.get();
    }
};

    std::ostream& operator<<(std::ostream& o, const Player& p);

#endif
