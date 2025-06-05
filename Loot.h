#pragma once
#include <string>
#include <SFML/Graphics.hpp>

struct Loot {
    std::string name;
    int cost;
    sf::Texture texture;
    std::string texturePath;

    Loot(const std::string& name, const int& cost, const std::string& texturePath = "")
        : name(name), cost(cost), texturePath(texturePath) {
        if (!texturePath.empty()) {
            texture.loadFromFile(texturePath);
        }
    }
};
