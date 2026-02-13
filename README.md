# dungeons-dragons-smart-pointers
A C++ RPG engine logic implementing Dungeons &amp; Dragons mechanics. Focuses on advanced memory management using std::shared_ptr and std::weak_ptr to handle complex object relationships.
---
# Dungeons & Dragons Smart Pointer Project

A C++ implementation of core RPG mechanics (Heroes, Monsters, and Campaigns) designed to demonstrate advanced memory management and object-oriented design patterns.

## Technical Highlight: Smart Pointer Logic
The core of this project is the sophisticated use of the **C++ Smart Pointer Library** to manage object lifecycles and prevent circular dependencies:
- **`std::shared_ptr`**: Used for owning references to Heroes and Campaigns, ensuring objects stay alive as long as they are needed.
- **`std::weak_ptr`**: Used for "observer" relationships (e.g., a Hero's reference to their active Campaign) to prevent memory leaks and circular reference cycles.
- **`std::enable_shared_from_this`**: Implemented to safely generate `shared_ptr` instances from within class methods.

## Features & Architecture

### Hero System
- Implementation of various Hero Classes (Barbarian, Wizard, etc.) and Species.
- Dynamic ability management (Strength, Dexterity, etc.) with validation.
- Level-up mechanics and automated "Campaign Log" (logbook) to track history.

### Monster System
- **Inheritance & Polymorphism**: Base `Monster` class with specialized `Elite_Monster` (with defense mechanics) and `Standard_Monster`.
- Abstract interfaces for combat calculations.

### Campaign & Player Management
- **Campaign Logic**: Managing groups of heroes, encounter mechanics, and level requirements.
- **Player Ownership**: Players can create heroes and transfer campaign ownership.
- **Automatic Cleanup**: Methods to remove "dead" or expired hero references from active containers.

## Technical Stack
- **Language:** Modern C++ (C++17/20)
- **Memory Management:** RAII, Smart Pointers (`shared_ptr`, `weak_ptr`)
- **STL Containers:** `std::map`, `std::vector`, `std::set`
- **Error Handling:** Robust exception system for data validation.

## Testing
The project includes a `main.cpp` that simulates a full game session:
1. Creating players and heroes.
2. Initializing campaigns.
3. Simulating monster encounters and combat.
4. Transferring campaign ownership between players.

---
*Developed as a specialized project for the "Programmierung 2" course, focusing on smart pointer architecture.*
