#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include <vector>

class Store {
public:
    Store();
    void ShowStoreMenu(Player& player, sf::RenderWindow& window, sf::Font& font, std::vector<Loot>& Museum);
    void SellLootMenu(Player& player, sf::RenderWindow& window, sf::Font& font, std::vector<Loot>& Museum);
private:
    sf::Texture storeTexture;
    sf::Texture chosestoreTexture;
    sf::Texture sellLootTexture;

    struct Food {
        std::string name;
        int eat;
        int cost;
        std::string texturePath;
        sf::Texture texture;

        Food(const std::string& name, const int& eat, const int& cost, const std::string& texPath = "")
            : name(name), eat(eat), cost(cost), texturePath(texPath) {
            if (!texPath.empty()) {
                texture.loadFromFile(texPath);
            }
        }
    };

    void BuyFood(Player& player, sf::RenderWindow& window, sf::Font& font);
    void BuyEquipment(Player& player, sf::RenderWindow& window, sf::Font& font);
    void ShowMessage(sf::RenderWindow& window, sf::Font& font, const std::string& message);

    void DrawFoodItems(sf::RenderWindow& window,
        const Food foods[],
        const std::vector<sf::Texture>& textures,
        const std::vector<sf::Vector2f>& positions,
        int selectedItem,
        const sf::Font& font);

    void DrawEquipmentItems(sf::RenderWindow& window,
        const Equipment equipments[],
        const std::vector<sf::Texture>& textures,
        const std::vector<sf::Vector2f>& positions,
        int selectedItem,
        const sf::Font& font);
};