#include "Store.h"
#include "GameMenu.h"
#include <vector>

Store::Store() {
    if (!storeTexture.loadFromFile("store_bg.jpg")) {
        throw std::runtime_error("Failed to load store texture");
    }
    if (!chosestoreTexture.loadFromFile("choses_bg.jpg")) {
        throw std::runtime_error("Failed to load store texture");
    }
    if (!sellLootTexture.loadFromFile("sellloot_bg.jpg")) {
        throw std::runtime_error("Failed to load sell loot texture");
    }
}

void Store::BuyFood(Player& player, sf::RenderWindow& window, sf::Font& font) {
    sf::Sprite background(storeTexture);

    Food foods[] = {
        {"Apple", 10, 10, "apple.png"},
        {"Bread", 20, 25, "bread.png"},
        {"Toffee-cinnamon pie", 50, 100, "pie.png"}
    };

    std::vector<sf::Texture> foodTextures;
    for (const auto& eq : foods) {
        sf::Texture tex;
        if (tex.loadFromFile(eq.texturePath)) {
            foodTextures.push_back(tex);
        }
    }

    std::vector<sf::Vector2f> positions = {
        {window.getSize().x * 0.25f, window.getSize().y * 0.4f},
        {window.getSize().x * 0.5f, window.getSize().y * 0.4f},
        {window.getSize().x * 0.75f, window.getSize().y * 0.4f}
    };

    int selectedItem = 0;
    bool inStore = true;

    while (inStore && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Left) {
                    selectedItem = (selectedItem - 1 + 3) % 3;
                }
                if (event.key.code == sf::Keyboard::Right) {
                    selectedItem = (selectedItem + 1) % 3;
                }
                if (event.key.code == sf::Keyboard::Return) {
                    Food selectedFood = foods[selectedItem];

                    if (player.getMoney() < selectedFood.cost) {
                        sf::Text errorMsg;
                        errorMsg.setFont(font);
                        errorMsg.setString("Not enough money!");
                        errorMsg.setCharacterSize(50);
                        errorMsg.setFillColor(sf::Color::Red);
                        errorMsg.setPosition(window.getSize().x / 2 - errorMsg.getLocalBounds().width / 2, 100);

                        window.draw(background);
                        DrawFoodItems(window, foods, foodTextures, positions, selectedItem, font);
                        window.draw(errorMsg);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                    else {
                        player.addMoney(-selectedFood.cost);
                        player.addFood(selectedFood.eat);

                        sf::Text successMsg;
                        successMsg.setFont(font);
                        successMsg.setString("Purchased: " + selectedFood.name);
                        successMsg.setCharacterSize(50);
                        successMsg.setFillColor(sf::Color::Green);
                        successMsg.setPosition(window.getSize().x / 2 - successMsg.getLocalBounds().width / 2, 100);

                        window.draw(background);
                        DrawFoodItems(window, foods, foodTextures, positions, selectedItem, font);
                        window.draw(successMsg);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    inStore = false;
                }
            }
        }

        window.clear();
        window.draw(background);

        sf::Text balanceText;
        balanceText.setFont(font);
        balanceText.setString("Balance: " + std::to_string(player.getMoney()) + " euro");
        balanceText.setCharacterSize(40);
        balanceText.setFillColor(sf::Color::White);
        balanceText.setPosition(50, 50);
        window.draw(balanceText);

        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Left/Right: Select | Enter: Buy | ESC: Exit");
        hintText.setCharacterSize(30);
        hintText.setFillColor(sf::Color::White);
        hintText.setPosition(window.getSize().x / 2 - hintText.getLocalBounds().width / 2, window.getSize().y - 50);
        window.draw(hintText);

        DrawFoodItems(window, foods, foodTextures, positions, selectedItem, font);

        window.display();
    }
}

void Store::DrawFoodItems(sf::RenderWindow& window, const Food foods[], const std::vector<sf::Texture>& textures, const std::vector<sf::Vector2f>& positions, int selectedItem, const sf::Font& font) {

    for (int i = 0; i < 3; ++i) {
        if (i < textures.size()) {
            sf::Sprite itemSprite(textures[i]);
            itemSprite.setOrigin(textures[i].getSize().x / 2, textures[i].getSize().y / 2);
            itemSprite.setPosition(positions[i]);

            if (i == selectedItem) {
                itemSprite.setScale(0.75f, 0.75f);

                sf::RectangleShape border(sf::Vector2f(textures[i].getSize().x * 0.75f, textures[i].getSize().y * 0.75f));
                border.setOrigin(border.getSize().x / 2, border.getSize().y / 2);
                border.setPosition(positions[i]);
                border.setFillColor(sf::Color::Transparent);
                border.setOutlineColor(sf::Color::Yellow);
                border.setOutlineThickness(3);
                window.draw(border);
            }
            else {
                itemSprite.setScale(0.5f, 0.5f);
            }

            window.draw(itemSprite);

            sf::Text itemText;
            itemText.setFont(font);
            itemText.setString(foods[i].name + "\n" +
                "Cost: " + std::to_string(foods[i].cost) + " euro\n" +
                "Hunger: " + std::to_string(foods[i].eat));
            itemText.setCharacterSize(30);
            itemText.setFillColor(i == selectedItem ? sf::Color::Yellow : sf::Color::White);
            itemText.setPosition(positions[i].x - itemText.getLocalBounds().width / 2,
                positions[i].y + textures[i].getSize().y / 2 + 20);
            window.draw(itemText);
        }
    }
};

void Store::BuyEquipment(Player& player, sf::RenderWindow& window, sf::Font& font) {
    sf::Sprite background(storeTexture);

    Equipment equipments[] = {
        {"Brush", 10, 15, "brush.png"},
        {"Shovel", 25, 50, "shovel.png"},
        {"Pickaxe", 40, 80, "pickaxe.png"}
    };

    std::vector<sf::Texture> equipmentTextures;
    for (const auto& eq : equipments) {
        sf::Texture tex;
        if (tex.loadFromFile(eq.imagePath)) { 
            equipmentTextures.push_back(tex);
        }
    }

    std::vector<sf::Vector2f> positions = {
        {window.getSize().x * 0.25f, window.getSize().y * 0.4f},
        {window.getSize().x * 0.5f, window.getSize().y * 0.4f},
        {window.getSize().x * 0.75f, window.getSize().y * 0.4f}
    };

    int selectedItem = 0;
    bool inStore = true;

    while (inStore && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Left) {
                    selectedItem = (selectedItem - 1 + 3) % 3;
                }
                if (event.key.code == sf::Keyboard::Right) {
                    selectedItem = (selectedItem + 1) % 3;
                }
                if (event.key.code == sf::Keyboard::Return) {
                    Equipment selectedTool = equipments[selectedItem];

                    if (player.getMoney() < selectedTool.cost_of_equipment) {
                        sf::Text errorMsg;
                        errorMsg.setFont(font);
                        errorMsg.setString("Not enough money!");
                        errorMsg.setCharacterSize(50);
                        errorMsg.setFillColor(sf::Color::Red);
                        errorMsg.setPosition(window.getSize().x / 2 - errorMsg.getLocalBounds().width / 2, 100);

                        window.draw(background);
                        DrawEquipmentItems(window, equipments, equipmentTextures, positions, selectedItem, font);
                        window.draw(errorMsg);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                    else {
                        player.addMoney(-selectedTool.cost_of_equipment);
                        player.addEquipment(selectedTool);

                        sf::Text successMsg;
                        successMsg.setFont(font);
                        successMsg.setString("Purchased: " + selectedTool.name_of_equipment);
                        successMsg.setCharacterSize(50);
                        successMsg.setFillColor(sf::Color::Green);
                        successMsg.setPosition(window.getSize().x / 2 - successMsg.getLocalBounds().width / 2, 100);

                        window.draw(background);
                        DrawEquipmentItems(window, equipments, equipmentTextures, positions, selectedItem, font);
                        window.draw(successMsg);
                        window.display();
                        sf::sleep(sf::seconds(1));
                    }
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    inStore = false;
                }
            }
        }

        window.clear();
        window.draw(background);

        sf::Text balanceText;
        balanceText.setFont(font);
        balanceText.setString("Balance: " + std::to_string(player.getMoney()) + " euro");
        balanceText.setCharacterSize(40);
        balanceText.setFillColor(sf::Color::White);
        balanceText.setPosition(50, 50);
        window.draw(balanceText);

        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Left/Right: Select | Enter: Buy | ESC: Exit");
        hintText.setCharacterSize(30);
        hintText.setFillColor(sf::Color::White);
        hintText.setPosition(window.getSize().x / 2 - hintText.getLocalBounds().width / 2, window.getSize().y - 50);
        window.draw(hintText);

        DrawEquipmentItems(window, equipments, equipmentTextures, positions, selectedItem, font);

        window.display();
    }
}

void Store::DrawEquipmentItems(sf::RenderWindow& window, const Equipment equipments[], const std::vector<sf::Texture>& textures, const std::vector<sf::Vector2f>& positions, int selectedItem, const sf::Font& font) {

    for (int i = 0; i < 3; ++i) {
        if (i < textures.size()) {
            sf::Sprite itemSprite(textures[i]);
            itemSprite.setOrigin(textures[i].getSize().x / 2, textures[i].getSize().y / 2);
            itemSprite.setPosition(positions[i]);

            if (i == selectedItem) {
                itemSprite.setScale(0.75f, 0.75f);

                sf::RectangleShape border(sf::Vector2f(textures[i].getSize().x * 0.75f, textures[i].getSize().y * 0.75f));
                border.setOrigin(border.getSize().x / 2, border.getSize().y / 2);
                border.setPosition(positions[i]);
                border.setFillColor(sf::Color::Transparent);
                border.setOutlineColor(sf::Color::Yellow);
                border.setOutlineThickness(3);
                window.draw(border);
            }
            else {
                itemSprite.setScale(0.5f, 0.5f);
            }

            window.draw(itemSprite);

            sf::Text itemText;
            itemText.setFont(font);
            itemText.setString(equipments[i].name_of_equipment + "\n" +
                "Cost: " + std::to_string(equipments[i].cost_of_equipment) + " euro\n" +
                "Durability: " + std::to_string(equipments[i].count_of_use));
            itemText.setCharacterSize(30);
            itemText.setFillColor(i == selectedItem ? sf::Color::Yellow : sf::Color::White);
            itemText.setPosition(positions[i].x - itemText.getLocalBounds().width / 2,
                positions[i].y + textures[i].getSize().y / 2 + 20);
            window.draw(itemText);
        }
    }
}

void Store::ShowStoreMenu(Player& player, sf::RenderWindow& window, sf::Font& font, std::vector<Loot>& Museum) {
    sf::Sprite background(chosestoreTexture);

    sf::String menuItems[] = { L"Buy food", L"Buy equipment", L"Sell loot", L"Exit"};
    game::GameMenu storeMenu(&window, window.getSize().x / 2, window.getSize().y / 2 - 150, 4, menuItems, 50, 80);
    storeMenu.setColorTextMenu(sf::Color::White, sf::Color::Yellow, sf::Color::Black);
    storeMenu.AlignMenu(2);

    bool inStore = true;
    while (inStore && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Up) storeMenu.MoveUp();
                if (event.key.code == sf::Keyboard::Down) storeMenu.MoveDown();
                if (event.key.code == sf::Keyboard::Return) {
                    switch (storeMenu.getSelectedMenuNumber()) {
                    case 0: BuyFood(player, window, font); break;
                    case 1: BuyEquipment(player, window, font); break;
                    case 2: SellLootMenu(player, window, font, Museum); break;
                    case 3: inStore = false; break;
                    }
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    inStore = false;
                }
            }
        }

        window.clear();
        window.draw(background);

        sf::Text balanceText;
        balanceText.setFont(font);
        balanceText.setCharacterSize(40);
        balanceText.setFillColor(sf::Color::White);
        balanceText.setString("Balance: " + std::to_string(player.getMoney()) + " euro");
        balanceText.setPosition(50, 50);
        window.draw(balanceText);

        storeMenu.draw();
        window.display();
    }
}

void Store::SellLootMenu(Player& player, sf::RenderWindow& window, sf::Font& font, std::vector<Loot>& Museum) {
    if (player.getInventory().empty()) {
        sf::Sprite background(sellLootTexture);
        window.clear();
        window.draw(background);

        sf::Text msg("Your inventory is empty!", font, 50);
        msg.setFillColor(sf::Color::White);
        msg.setOutlineColor(sf::Color::Black);
        msg.setOutlineThickness(2.0f);
        msg.setPosition(window.getSize().x / 2 - msg.getLocalBounds().width / 2,
            window.getSize().y / 2 - msg.getLocalBounds().height / 2);

        window.draw(msg);
        window.display();
        sf::sleep(sf::seconds(1.5f));
        return;
    }

    size_t currentIndex = 0;
    bool inSellMenu = true;

    sf::Text sellButton("Sell", font, 50);
    sellButton.setFillColor(sf::Color::Green);
    sellButton.setPosition(window.getSize().x / 2 - 150, window.getSize().y - 150);

    while (inSellMenu && window.isOpen() && currentIndex < player.getInventory().size()) {
        const Loot& currentLoot = player.getInventory()[currentIndex];

        sf::Sprite lootSprite(currentLoot.texture);
        lootSprite.setPosition(window.getSize().x / 2 - lootSprite.getGlobalBounds().width / 2,
            window.getSize().y / 2 - lootSprite.getGlobalBounds().height / 2);

        sf::Text lootInfo(currentLoot.name + "\nValue: " + std::to_string(currentLoot.cost) + " euro", font, 40);
        lootInfo.setFillColor(sf::Color::White);
        lootInfo.setOutlineColor(sf::Color::Black);
        lootInfo.setOutlineThickness(2.0f);
        lootInfo.setPosition(window.getSize().x / 2 - lootInfo.getLocalBounds().width / 2,
            window.getSize().y - 200);

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                inSellMenu = false;
            }

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Left) {
                    currentIndex = (currentIndex == 0) ? player.getInventory().size() - 1 : currentIndex - 1;
                }
                if (event.key.code == sf::Keyboard::Right) {
                    currentIndex = (currentIndex + 1) % player.getInventory().size();
                }
                if (event.key.code == sf::Keyboard::Return) {
                    player.addMoney(currentLoot.cost);
                    Museum.push_back(currentLoot);
                    player.removeLoot(currentIndex);
                    ShowMessage(window, font, "Sold for " + std::to_string(currentLoot.cost) + " euro!");
                    if (player.getInventory().empty()) {
                        inSellMenu = false;
                    }
                    else {
                        currentIndex = 0;
                    }
                }
            }
        }

        sf::Sprite background(sellLootTexture);
        window.clear();
        window.draw(background);

        window.draw(lootSprite);
        window.draw(lootInfo);

        sf::Text balanceText("Balance: " + std::to_string(player.getMoney()) + " euro", font, 40);
        balanceText.setPosition(20, 20);
        window.draw(balanceText);

        window.display();
    }
}

void Store::ShowMessage(sf::RenderWindow& window, sf::Font& font, const std::string& message) {
    sf::Text msgText(message, font, 50);
    msgText.setFillColor(sf::Color::White);
    msgText.setOutlineColor(sf::Color::Black);
    msgText.setOutlineThickness(2.0f);
    msgText.setPosition(window.getSize().x / 2 - msgText.getLocalBounds().width / 2,
        window.getSize().y / 2 - msgText.getLocalBounds().height / 2);

    sf::Sprite background(sellLootTexture);
    window.clear();
    window.draw(background);
    window.draw(msgText);
    window.display();
    sf::sleep(sf::seconds(1.5f));
}