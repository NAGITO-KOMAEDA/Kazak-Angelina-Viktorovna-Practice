#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Loot.h"

class Player;

class Expedition {
protected:
    std::string location;
    int cost;
    std::vector<Loot> PossibleLoot;
    sf::Texture backgroundTexture;
    sf::Texture choseexpeditionTexture;

public:
    Expedition(const std::string& loc, const int& cost, const std::string& bgPath = "");
    virtual ~Expedition() = default;

    virtual Loot GenerateLoot();
    virtual bool Attempt(Loot& loot);
    virtual void dig(Player& player, sf::RenderWindow& window, sf::Font& font);

    int getCost() const;
    std::string getLocation() const;
    const sf::Texture& getBackground() const;
    const sf::Texture& getChoseExpeditionTexture() const;
    const std::vector<Loot>& getPossibleLoot() const;
};

class DesertExpedition : public Expedition {
public:
    DesertExpedition();
};

class OceanExpedition : public Expedition {
public:
    OceanExpedition();
};

class ForestExpedition : public Expedition {
public:
    ForestExpedition();
};
