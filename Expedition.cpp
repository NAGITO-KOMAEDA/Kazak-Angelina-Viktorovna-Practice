#include "Expedition.h"
#include "Player.h"
#include <random>   

std::random_device rd;
std::uniform_int_distribution<int> you_trying(0, 10);
std::uniform_int_distribution<int> you_trying2(0, 10);

Expedition::Expedition(const std::string& loc, const int& cost, const std::string& bgPath)
    : location(loc), cost(cost) {
    if (!bgPath.empty()) {
        backgroundTexture.loadFromFile(bgPath);
    }
    if (!choseexpeditionTexture.loadFromFile("chosee_bg.jpg")) {
        throw std::runtime_error("Failed to load store texture");
    }
}

Loot Expedition::GenerateLoot() {
    std::uniform_int_distribution<int> gen_loot(0, PossibleLoot.size() - 1);
    int list_of_cost_of_loot[] = { 3, 7, 13, 15, 20, 30, 46, 54, 70, 100, 243, 263, 376, 392, 560 };
    std::uniform_int_distribution<int> list_of_cost_of_looot(0, 14);
    Loot found = PossibleLoot[gen_loot(rd)];
    found.cost = list_of_cost_of_loot[list_of_cost_of_looot(rd)];
    return found;
}

bool Expedition::Attempt(Loot& loot) {
    return you_trying(rd) % 2 != 0;
}

void Expedition::dig(Player& player, sf::RenderWindow& window, sf::Font& font) {
    if (player.getMoney() < cost) {
        sf::Text errorMsg;
        errorMsg.setFont(font);
        errorMsg.setString("Not enough money for this expedition!");
        errorMsg.setCharacterSize(50);
        errorMsg.setFillColor(sf::Color::Red);
        errorMsg.setPosition(window.getSize().x / 2 - errorMsg.getLocalBounds().width / 2,
            window.getSize().y / 2 - errorMsg.getLocalBounds().height / 2);

        window.clear();
        window.draw(errorMsg);
        window.display();
        sf::sleep(sf::seconds(2));
        return;
    }
    player.addMoney(-cost);
    sf::Sprite background(backgroundTexture);

    sf::Text message;
    message.setFont(font);
    message.setCharacterSize(50);
    message.setFillColor(sf::Color::White);
    message.setOutlineColor(sf::Color::Black);
    message.setOutlineThickness(2.0f);
    message.setPosition(window.getSize().x / 2 - message.getLocalBounds().width / 2,
        window.getSize().y / 2 - message.getLocalBounds().height / 2);

    sf::Text digMessage;
    digMessage.setFont(font);
    digMessage.setString("Press Space to dig");
    digMessage.setCharacterSize(50);
    digMessage.setFillColor(sf::Color::White);
    digMessage.setOutlineColor(sf::Color::Black);
    digMessage.setOutlineThickness(2.0f);
    digMessage.setStyle(sf::Text::Bold);
    digMessage.setPosition(window.getSize().x / 2 - digMessage.getLocalBounds().width / 2,
        window.getSize().y / 2 - digMessage.getLocalBounds().height / 2);

    sf::Text controlsText;
    controlsText.setFont(font);
    controlsText.setCharacterSize(34);
    controlsText.setFillColor(sf::Color::Yellow);
    controlsText.setOutlineColor(sf::Color::Black);
    controlsText.setOutlineThickness(2.0f);
    controlsText.setString("dig - SPACE | keep - ENTER | throw away - UP | exit - ESC");
    controlsText.setPosition(window.getSize().x / 2 - controlsText.getLocalBounds().width / 2, window.getSize().y - 50);

    sf::Text playerStatsText;
    playerStatsText.setFont(font);
    playerStatsText.setCharacterSize(50);
    playerStatsText.setFillColor(sf::Color::White);
    playerStatsText.setOutlineColor(sf::Color::Black);
    playerStatsText.setOutlineThickness(2.0f);
    playerStatsText.setPosition(20, 20);

    bool inDigging = true;
    bool showInitialMessage = false;
    while (inDigging && window.isOpen()) {
        std::string statsStr = "Food: " + std::to_string(player.getFood()) + "\nEquipment:\n";
        for (const auto& eq : player.getEquipments()) {
            statsStr += "- " + eq.name_of_equipment + " (" + std::to_string(eq.count_of_use) + " uses left)\n";
        }
        playerStatsText.setString(statsStr);

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    inDigging = false;
                }

                if (event.key.code == sf::Keyboard::Space) {
                    if (player.getFood() <= 0) {
                        window.clear();
                        message.setString("You don't have any food!\nComing back to base...");
                        window.draw(background);
                        window.draw(playerStatsText);
                        window.draw(message);
                        window.draw(controlsText);
                        window.display();
                        sf::sleep(sf::seconds(2));
                        inDigging = false;
                        continue;
                    }

                    if (player.getEquipments().empty()) {
                        window.clear();
                        message.setString("You don't have any equipment!");
                        message.setPosition(
                            window.getSize().x / 2 - message.getLocalBounds().width / 2,
                            window.getSize().y / 2 - message.getLocalBounds().height / 2
                        );
                        window.draw(background);
                        window.draw(playerStatsText);
                        window.draw(message);
                        window.draw(controlsText);
                        window.display();
                        sf::sleep(sf::seconds(2));
                        inDigging = false;
                        continue;
                    }

                    player.addFood(-1);
                    Equipment eq = player.getEquipments()[0];
                    eq.count_of_use--;
                    player.updateEquipment(0, eq);
                    if (eq.count_of_use <= 0) {
                        player.removeEquipment(0);
                        window.clear();
                        message.setString("Equipment is broken!");
                        window.clear();
                        window.draw(background);
                        window.draw(playerStatsText);
                        window.draw(message);
                        window.draw(controlsText);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                    if (you_trying2(rd) % 2 != 0) {
                        Loot found = GenerateLoot();
                        message.setString("");
                        sf::Sprite lootSprite(found.texture);

                        if (found.texture.getSize().x == 0) {
                            sf::Texture defaultTexture;
                            if (defaultTexture.loadFromFile("default_loot.jpg")) {
                                lootSprite.setTexture(defaultTexture);
                            }
                        }

                        lootSprite.setPosition(window.getSize().x / 2 - lootSprite.getGlobalBounds().width / 2,
                            window.getSize().y / 2 - lootSprite.getGlobalBounds().height / 2);

                        sf::Text lootInfo;
                        lootInfo.setFont(font);
                        lootInfo.setString(found.name + "\nValue: " + std::to_string(found.cost) + " euro");
                        lootInfo.setCharacterSize(40);
                        lootInfo.setFillColor(sf::Color::White);
                        lootInfo.setOutlineColor(sf::Color::Black);
                        lootInfo.setOutlineThickness(2.0f);
                        lootInfo.setPosition(window.getSize().x / 2 - lootInfo.getLocalBounds().width / 2,
                            window.getSize().y / 2 + lootSprite.getGlobalBounds().height / 2);

                        bool inLootDecision = true;
                        while (inLootDecision && window.isOpen()) {
                            std::string statsStr = "Food: " + std::to_string(player.getFood()) + "\nEquipment:\n";
                            for (const auto& eq : player.getEquipments()) {
                                statsStr += "- " + eq.name_of_equipment + " (" + std::to_string(eq.count_of_use) + " uses left)\n";
                            }
                            playerStatsText.setString(statsStr);

                            sf::Event lootEvent;
                            while (window.pollEvent(lootEvent)) {
                                if (lootEvent.type == sf::Event::Closed) {
                                    window.close();
                                    return;
                                }

                                if (lootEvent.type == sf::Event::KeyPressed) {
                                    if (lootEvent.key.code == sf::Keyboard::Enter) {
                                        window.clear();
                                        if (Attempt(found)) {
                                            player.AddLoot(found);
                                            message.setString("You got: " + found.name);
                                            message.setPosition(
                                                window.getSize().x / 2 - message.getLocalBounds().width / 2,
                                                window.getSize().y / 2 - message.getLocalBounds().height / 2
                                            );
                                            sf::RectangleShape effect(sf::Vector2f(window.getSize().x, window.getSize().y));
                                            effect.setFillColor(sf::Color(0, 255, 0, 100));
                                            window.draw(background);
                                            window.draw(playerStatsText);
                                            window.draw(lootSprite);
                                            window.draw(lootInfo);
                                            window.draw(effect);
                                            window.draw(message);
                                            window.draw(controlsText);
                                            window.display();
                                            sf::sleep(sf::seconds(1));
                                        }
                                        else {
                                            message.setString("Sorry, you broke: " + found.name);
                                            message.setPosition(
                                                window.getSize().x / 2 - message.getLocalBounds().width / 2,
                                                window.getSize().y / 2 - message.getLocalBounds().height / 2
                                            );
                                            sf::RectangleShape effect(sf::Vector2f(window.getSize().x, window.getSize().y));
                                            effect.setFillColor(sf::Color(255, 0, 0, 100));
                                            window.draw(background);
                                            window.draw(playerStatsText);
                                            window.draw(lootSprite);
                                            window.draw(effect);
                                            window.draw(message);
                                            window.draw(controlsText);
                                            window.display();
                                            sf::sleep(sf::seconds(1));
                                        }
                                        inLootDecision = false;
                                    }
                                    else if (lootEvent.key.code == sf::Keyboard::Up) {
                                        window.clear();
                                        message.setString("You threw away: " + found.name);
                                        message.setPosition(
                                            window.getSize().x / 2 - message.getLocalBounds().width / 2,
                                            window.getSize().y / 2 - message.getLocalBounds().height / 2
                                        );
                                        window.draw(background);
                                        window.draw(playerStatsText);
                                        window.draw(lootSprite);
                                        window.draw(message);
                                        window.draw(controlsText);
                                        window.display();
                                        sf::sleep(sf::seconds(1));
                                        inLootDecision = false;
                                    }
                                    else if (lootEvent.key.code == sf::Keyboard::Escape) {
                                        inLootDecision = false;
                                    }
                                }
                            }

                            window.clear();
                            window.draw(background);
                            window.draw(playerStatsText);
                            window.draw(lootSprite);
                            window.draw(lootInfo);
                            window.draw(message);
                            window.draw(controlsText);
                            window.display();
                        }
                    }
                    else {
                        window.clear();
                        message.setString("You didn't find anything T_T");
                        message.setPosition(
                            window.getSize().x / 2 - message.getLocalBounds().width / 2,
                            window.getSize().y / 2 - message.getLocalBounds().height / 2
                        );
                        window.draw(background);
                        window.draw(playerStatsText);
                        window.draw(message);
                        window.draw(controlsText);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                }
            }
        }

        window.clear();
        window.draw(background);
        window.draw(playerStatsText);
        window.draw(digMessage);
        window.draw(controlsText);
        window.display();
    }
}

int Expedition::getCost() const { return cost; }
std::string Expedition::getLocation() const { return location; }
const sf::Texture& Expedition::getBackground() const { return backgroundTexture; }
const sf::Texture& Expedition::getChoseExpeditionTexture() const { return choseexpeditionTexture; }
const std::vector<Loot>& Expedition::getPossibleLoot() const { return PossibleLoot; }

DesertExpedition::DesertExpedition()
    : Expedition("Desert", 50, "desert_bg.jpg") {
    PossibleLoot = {
        Loot("Whale fossil", 200, "whale_fossil.png"),
        Loot("Clay pot", 50, "clay_pot.png"),
        Loot("Dino skull", 25, "dino_skull.png"),
        Loot("Scrolls", 500, "scrolls.png")
    };
}

OceanExpedition::OceanExpedition()
    : Expedition("Ocean", 40, "ocean_bg.jpg") {
    PossibleLoot = {
        Loot("Plant prints", 20, "plant_prints.png"),
        Loot("Corals", 15, "corals.png"),
        Loot("Brachiopod", 30, "brachiopod.png"),
        Loot("Cephalopod", 80, "cephalopod.png")
    };
}

ForestExpedition::ForestExpedition()
    : Expedition("Forest", 30, "forest_bg.jpg") {
    PossibleLoot = {
        Loot("Fossil wood", 100, "fossil_wood.png"),
        Loot("Saber tooth", 150, "saber_tooth.png"),
        Loot("Mammoth bones", 200, "mammoth_bones.png"),
        Loot("Cave paintings", 300, "cave_paintings.png")
    };
}