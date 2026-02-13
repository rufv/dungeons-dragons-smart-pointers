#ifndef HERO_H
#define HERO_H

#include "hero_info.h"
#include<string>
#include<iostream>
#include<map>
#include<memory>


class Monster;
class Campaign;

class Hero {
private:
  unsigned id;
  std::string name;
  Hero_Class hero_class;
  Hero_Species hero_species;
  unsigned level = 1;
  unsigned max_hp;
  unsigned current_hp;
  std::map<std::string, unsigned> abilities;
  static unsigned next_id;
  
  std::map<std::string, unsigned> campaign_log;
  std::weak_ptr<Campaign> active_campaign;

public:
  Hero(std::string name, Hero_Class hero_class, Hero_Species hero_species, unsigned max_hp, const std::map<std::string,unsigned>& abilities);

  unsigned level_up();

  bool fight(Monster& m);

  std::ostream& print(std::ostream& o) const;

  //Getters
  unsigned get_id() const { return id; }
  unsigned get_level() const { return level; }
  unsigned get_current_hp() const { return current_hp; }
  unsigned get_max_hp() const { return max_hp; }
  const std::string& get_name() const { return name; }

  //Addition
  void leave_campaign();
  bool is_in_campaign() const;
  void log_campaign_result(const std::string& campaign_name, unsigned gained_levels);
  const std::map<std::string, unsigned>& get_campaign_log() const;
  void print_campaign_log(std::ostream& o) const;
  void set_campaign(std::shared_ptr<Campaign> campaign);


  
};

std::ostream& operator<<(std::ostream& o, const Hero& obj);


#endif