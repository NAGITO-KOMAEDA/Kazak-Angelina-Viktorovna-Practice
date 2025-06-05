#pragma once
#include <vector>
#include <string>
#include <sstream>
#include "Loot.h"
#include "Equipment.h"

class Expedition;

class Player {
private:
    int money;
    int food;
    std::vector<Equipment> equipments;
    std::vector<Loot> inventory;
public:
    Player(const int& money = 100, const int& food = 5);

    void AddLoot(const Loot& loot);
    std::string GetInfo() const;
    void SaveToFile(const std::string& filename, const std::vector<Loot>& Museum) const;
    void loadFromFile(const std::string& filename, std::vector<Loot>& Museum);

    int getMoney() const;
    int getFood() const;
    const std::vector<Equipment>& getEquipments() const;
    const std::vector<Loot>& getInventory() const;

    void addMoney(int amount);
    void addFood(int amount);
    void removeEquipment(int index);
    void removeLoot(int index);
    void addEquipment(const Equipment& eq);
    void updateEquipment(int index, const Equipment& eq);
};