#include "hero.h"
#include "monster.h"
#include "campaign.h"
#include "player.h"
#include <iostream>
#include <map>
#include <memory>

std::map<std::string, unsigned> create_abilities() {
    return {
        {"Strength", 16},
        {"Dexterity", 14},
        {"Constitution", 12},
        {"Intelligence", 10},
        {"Wisdom", 8},
        {"Charisma", 13}
    };
}

int main() {
    try {
        std::cout << std::boolalpha;

        //players and heroes
        Player olivia("Olivia", "Brown");
        Player john("John", "Smith");
        auto abil = create_abilities();
        unsigned oid = olivia.create_hero("Thor", Hero_Class::BARBARIAN, Hero_Species::HUMAN, 120, abil);
        unsigned jid = john.create_hero("Elora", Hero_Class::RANGER, Hero_Species::ELF, 100, abil);

        //create a campaign and add a hero
        olivia.create_campaign("Forest Quest", 1, oid);
        std::cout << "Olivia created campaign Forest Quest\n";

        //John joining Olivia's campaign
        john.join_friends_campaign(olivia, jid);
        std::cout << "John joined Olivia's campaign\n";

        //attempt to rejoin
        try {
            john.join_friends_campaign(olivia, jid);
        } catch (std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }

        //campaign_encounter_monster
        Standard_Monster m1("Goblin", 30, 5);
        Elite_Monster m2("Orc", 80, 10, 3);
        olivia.campaign_encounter_monster(oid, m1);
        olivia.campaign_encounter_monster(oid, m2);
        olivia.campaign_encounter_monster(jid, m1);
        

        //the state and logbook
        std::cout << "\n=== State after battles ===\n";
        std::cout << olivia << "\n" << john << "\n";

        //logs of the campaigns of the heroes
        std::cout << "\n=== Logs ===\n";
        auto h1 = olivia.get_hero(oid);
        if (h1) h1->print_campaign_log(std::cout), std::cout << "\n";
        auto h2 = john.get_hero(jid);
        if (h2) h2->print_campaign_log(std::cout), std::cout << "\n";

        //John leaves and joins again
        h2->leave_campaign();
        std::cout << "\nJohn left campaign\n";
        john.join_friends_campaign(olivia, jid);
        std::cout << "John rejoined campaign\n";

        if (h2->is_in_campaign()) {
            std::cout << "John's hero successfully rejoined the campaign after leaving\n";
        } else {
            std::cerr << "Error: John's hero should be in campaign after rejoining\n";
        }

        //Checking print_campaign() without a campaign
        Player charlie("Charlie", "Noble");
        std::cout << "\n=== Charlie campaign status ===\n";
        charlie.print_campaign(std::cout);
        std::cout << "\n";

        //Transferring a campaign from Olivia to John
        olivia.transfer_campaign(john);
        std::cout << "\nOlivia transferred campaign to John\n";

        if (olivia.get_campaign()) {
            std::cerr << "Error: Olivia should not have a campaign after transfer\n";
        } else {
            std::cout << "Olivia successfully transferred the campaign\n";
        }
        if (john.get_campaign()) {
            std::cout << "John now owns the campaign\n";
        } else {
            std::cerr << "Error: John should own the campaign after transfer\n";
        }

        std::cout << "\n=== Post-transfer status ===\n";
        std::cout << "Olivia: " << olivia << "\nJohn: " << john << "\n\n";

        // Create low-level hero (level 1)
        unsigned low_id = john.create_hero("Weakling", Hero_Class::BARD, Hero_Species::GNOME, 50, abil);
        
        try {
            john.create_campaign("Impossible Quest", 5, low_id);
        } catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }

        try {
            john.join_friends_campaign(olivia, low_id);
        } catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }

        //remove dead (if someone died)
        unsigned removed = john.remove_dead();
        std::cout << "\nRemoved dead heroes from John: " << removed << "\n";

        //final logbook
        std::cout << "\n=== Final Logs ===\n";
            auto jh = john.get_hero(jid);
            if (jh) {
                std::cout << jh->get_name() << " log:\n";
                jh->print_campaign_log(std::cout);
                std::cout << "\n";
            }
            auto oh = olivia.get_hero(oid);
            if (oh) {
                std::cout << oh->get_name() << " log:\n";
                oh->print_campaign_log(std::cout);
                std::cout << "\n";
            }
        

    } catch (const std::exception& ex) {
        std::cerr << "EXCEPTION: " << ex.what() << "\n";
    }

    return 0;
}

//Output
/*
Olivia created campaign Forest Quest
John joined Olivia's campaign
Error: Hero is already in a campaign

=== State after battles ===
[Olivia Brown, {[0, Thor, (Barbarian, Human, 3), {13, 12, 14, 10, 16, 8}, (95/120) HP] Logbook for Thor: {Forest Quest: +2 Level(s)}}, [Forest Quest Campaign, Min_Level 1, {[0, Thor, (Barbarian, Human, 3), {13, 12, 14, 10, 16, 8}, (95/120) HP] Logbook for Thor: {Forest Quest: +2 Level(s)}, [1, Elora, (Ranger, Elf, 2), {13, 12, 14, 10, 16, 8}, (100/100) HP] Logbook for Elora: {Forest Quest: +1 Level(s)}}]]
[John Smith, {[1, Elora, (Ranger, Elf, 2), {13, 12, 14, 10, 16, 8}, (100/100) HP] Logbook for Elora: {Forest Quest: +1 Level(s)}}, []]

=== Logs ===
 Logbook for Thor: {Forest Quest: +2 Level(s)}
 Logbook for Elora: {Forest Quest: +1 Level(s)}

John left campaign
John rejoined campaign
John's hero successfully rejoined the campaign after leaving

=== Charlie campaign status ===
[]

Olivia transferred campaign to John
Olivia successfully transferred the campaign
John now owns the campaign

=== Post-transfer status ===
Olivia: [Olivia Brown, {[0, Thor, (Barbarian, Human, 3), {13, 12, 14, 10, 16, 8}, (95/120) HP] Logbook for Thor: {Forest Quest: +2 Level(s)}}, []]
John: [John Smith, {[1, Elora, (Ranger, Elf, 2), {13, 12, 14, 10, 16, 8}, (100/100) HP] Logbook for Elora: {Forest Quest: +1 Level(s)}}, [Forest Quest Campaign, Min_Level 1, {[0, Thor, (Barbarian, Human, 3), {13, 12, 14, 10, 16, 8}, (95/120) HP] Logbook for Thor: {Forest Quest: +2 Level(s)}, [1, Elora, (Ranger, Elf, 2), {13, 12, 14, 10, 16, 8}, (100/100) HP] Logbook for Elora: {Forest Quest: +1 Level(s)}}]]

Error: Hero level too low for campaign.
Error: Friend has no campaign

Removed dead heroes from John: 0

=== Final Logs ===
Elora log:
 Logbook for Elora: {Forest Quest: +1 Level(s)}
Thor log:
 Logbook for Thor: {Forest Quest: +2 Level(s)}
*/