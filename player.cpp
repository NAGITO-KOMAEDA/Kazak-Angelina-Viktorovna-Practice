#include "Player.h"
#include <fstream>
#include <sstream>
#include <iostream>

Player::Player(const int& money, const int& food) 
    : money(money), food(food) {}

void Player::AddLoot(const Loot& loot) {
    inventory.push_back(loot);
}

void Player::SaveToFile(const std::string& filename, const std::vector<Loot>& Museum) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Can't create save file!" << std::endl;
        return;
    }

    file << money << " " << food << "\n";

    file << equipments.size() << "\n";
    for (const Equipment& equipment : equipments) {
        file << equipment.name_of_equipment << "\n"
            << equipment.count_of_use << "\n"
            << equipment.cost_of_equipment << "\n"
            << equipment.imagePath << "\n";
    }

    file << inventory.size() << "\n";
    for (const Loot& loot : inventory) {
        file << loot.name << "\n"
            << loot.cost << "\n";
    }

    file << Museum.size() << "\n";
    for (const Loot& loot : Museum) {
        file << loot.name << "\n"
            << loot.cost << "\n"
            << loot.texturePath << "\n";
    }

    file.close();
}

void Player::loadFromFile(const std::string& filename, std::vector<Loot>& Museum) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Save file not found!" << std::endl;
        return;
    }

    file >> money >> food;

    int Equipment_Count;
    file >> Equipment_Count;
    equipments.clear();
    file.ignore();
    for (int i = 0; i < Equipment_Count; ++i) {
        std::string name, texturePath;
        int durability, cost;
        std::getline(file, name);
        file >> durability >> cost;
        file.ignore();
        std::getline(file, texturePath);
        equipments.emplace_back(name, durability, cost, texturePath);
    }

    int InventoryCount;
    file >> InventoryCount;
    inventory.clear();
    file.ignore();
    for (int i = 0; i < InventoryCount; ++i) {
        std::string name;
        int cost;
        std::getline(file, name);
        file >> cost;
        file.ignore();
        inventory.emplace_back(name, cost);
    }

    int MuseumCount;
    file >> MuseumCount;
    Museum.clear();
    file.ignore();
    for (int i = 0; i < MuseumCount; ++i) {
        std::string name, texturePath;
        int cost;
        std::getline(file, name);
        file >> cost;
        file.ignore();
        std::getline(file, texturePath);
        Museum.emplace_back(name, cost, texturePath);
    }

    file.close();
}

std::string Player::GetInfo() const {
    std::stringstream ss;
    ss << "Money: " << money << " euro\nFood: " << food << "\nEquipment:\n";
    for (const Equipment& equipment : equipments) {
        ss << "- " << equipment.name_of_equipment << " (Durability: " << equipment.count_of_use << ")\n";
    }
    return ss.str();
}

int Player::getMoney() const { return money; }
int Player::getFood() const { return food; }
const std::vector<Equipment>& Player::getEquipments() const { return equipments; }
const std::vector<Loot>& Player::getInventory() const { return inventory; }

void Player::addMoney(int amount) { money += amount; }
void Player::addFood(int amount) { food += amount; }
void Player::removeEquipment(int index) { equipments.erase(equipments.begin() + index); }
void Player::removeLoot(int index) { inventory.erase(inventory.begin() + index); }
void Player::addEquipment(const Equipment& eq) { equipments.push_back(eq); }
void Player::updateEquipment(int index, const Equipment& eq) { if (index >= 0 && index < equipments.size()) { equipments[index] = eq; } }