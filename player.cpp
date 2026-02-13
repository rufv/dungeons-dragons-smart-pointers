#include "player.h"
#include "hero_info.h"
#include "hero.h"
#include "campaign.h"
#include <string>
#include <memory>
#include <iostream>
#include <map>
#include <stdexcept>

Player::Player(const std::string& first_name, const std::string& last_name)
: first_name(first_name), last_name(last_name) {
    if (first_name.empty())
        throw std::runtime_error{"first name is empty"};
    if (last_name.empty())
        throw std::runtime_error{"last name is empty"};
}

unsigned Player::create_hero(const std::string& name, Hero_Class hero_class, Hero_Species hero_species, unsigned max_hp, const std::map<std::string, unsigned>& abilities) {
    auto hero = std::make_shared<Hero>(name, hero_class, hero_species, max_hp, abilities);
    unsigned id = hero->get_id();
    heroes[id] = hero;
    return id;
}

void Player::create_campaign(std::string name, unsigned min_level, unsigned id) {
    if (!heroes.count(id)) throw std::runtime_error("Hero not found");

    std::shared_ptr<Campaign> new_campaign = std::make_shared<Campaign>(std::move(name), min_level);

    new_campaign->add_hero(heroes.at(id));

    campaign = std::move(new_campaign);
}

void Player::join_friends_campaign(Player& pfriend, unsigned id) {
    if (!pfriend.campaign)
        throw std::runtime_error{"Friend has no campaign"};
    if (heroes.count(id) == 0)
        throw std::runtime_error{"Hero is not found"};
    auto hero_ptr = heroes.at(id);

    if (hero_ptr->get_level() < pfriend.campaign->get_min_level()) 
        throw std::runtime_error{"Hero level too low to join this campaign"};
    if (hero_ptr->is_in_campaign())
        throw std::runtime_error{"Hero is already in a campaign"};
    
    pfriend.campaign->add_hero(heroes.at(id)); //may throw
    hero_ptr->set_campaign(pfriend.campaign);

}

void Player::transfer_campaign(Player& pfriend) {
    if (!campaign)
        throw std::runtime_error{"No campaign to transfer"};

    pfriend.campaign = std::move(campaign);
}

unsigned Player::remove_dead() {
    unsigned removed = 0;
    for (auto it = heroes.begin(); it != heroes.end(); ) { 
        if (it->second->get_current_hp() == 0) {
            it = heroes.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

void Player::campaign_encounter_monster(unsigned id, Monster& m) {
    if (!campaign) {
        throw std::runtime_error("No campaign available.");
    }
    campaign->encounter_monster(id, m); //access to the method of Campaign object
}
    
std::ostream& Player::print_campaign(std::ostream& o) const {
    if (campaign) {
        o << *campaign;
    } else {
        o << "[]";
    }
    return o;
}

std::ostream& Player::print(std::ostream& o) const {
    o << "[" << first_name << " " << last_name << ", {";
    bool first = true;
    for (const auto& [id, hero] : heroes) {
        if (!first) o << ", ";
        first = false;
        o << *hero;
    }
    o << "}, ";
    print_campaign(o);
    o << "]";
    return o;
}


std::ostream& operator<<(std::ostream& o, const Player& p) {
    return p.print(o);
}