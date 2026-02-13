#ifndef CAMPAIGN_H
#define CAMPAIGN_H
#include<iostream>
#include<string>
#include<memory> 
#include<map>
#include<vector>
#include <utility>

class Hero;
class Monster;

class Campaign : public std::enable_shared_from_this<Campaign> {
private:
    std::string name;
    std::map<unsigned, std::weak_ptr<Hero>> heroes;
    unsigned min_level;
public:
    Campaign(std::string name, unsigned min_level);
    void add_hero(std::shared_ptr<Hero> h);
    void encounter_monster(unsigned id, Monster& m); 
    unsigned remove_dead_and_expired(); 
    std::ostream& print(std::ostream& o) const;
    
    void remove_hero(unsigned id);

    unsigned get_min_level() const { return min_level; }


};

std::ostream& operator<<(std::ostream& o, const Campaign& p);

#endif