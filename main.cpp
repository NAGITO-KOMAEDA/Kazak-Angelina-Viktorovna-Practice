#define NOMINMAX

#include <fstream>
#include <memory>
#include <sstream>
#include <algorithm>
#include <windows.h>
#include "GameMenu.h"
#include "Equipment.h"
#include "Expedition.h"
#include "MuseumView.h"
#include "Player.h"
#include "Loot.h"
#include "Store.h"

using namespace sf;

Player player;
Store store;
MuseumView museum;
std::vector<Loot> Museum;

void DeleteSaveFile() {
    std::remove("save.txt");
}

bool FileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

void ShowLoseScreen(RenderWindow& window, Font& font) {
    Texture loseTexture;
    loseTexture.loadFromFile("lose_bg.jpg");
    Sprite lose(loseTexture);

    Text loseText("You lose!", font, 80);
    loseText.setFillColor(Color::Red);
    loseText.setPosition(300, 300);

    DeleteSaveFile();
    sf::sleep(seconds(1));

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed || e.type == Event::KeyPressed)
                window.close();
        }
        window.clear();
        window.draw(lose);
        window.draw(loseText);
        window.display();
    }
}

void ShowExpeditionMenu(RenderWindow& window, Font& font) {
    ForestExpedition forest;
    DesertExpedition desert;
    OceanExpedition ocean;

    sf::Sprite background(forest.getChoseExpeditionTexture());
    
    sf::String menuItems[] = { L"Expedition in forest (Cost: " + std::to_string(forest.getCost()) + L" euro)", L"Expedition in desert (Cost: " + std::to_string(desert.getCost()) + L" euro)", L"Expedition in ocean (Cost: " + std::to_string(ocean.getCost()) + L" euro)", L"Exit" };
    game::GameMenu expMenu(&window, window.getSize().x / 2, 300, 4, menuItems, 60, 100);
    expMenu.setColorTextMenu(Color::White, Color::Yellow, Color::Black);
    expMenu.AlignMenu(2);

    bool inExpedition = true;
    while (inExpedition && window.isOpen()) {
        sf::Text balanceText;
        balanceText.setFont(font);
        balanceText.setString("Balance: " + std::to_string(player.getMoney()) + " euro");
        balanceText.setCharacterSize(40);
        balanceText.setFillColor(sf::Color::White);
        balanceText.setPosition(50, 50);

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyReleased) {
                if (event.key.code == Keyboard::Up) expMenu.MoveUp();
                if (event.key.code == Keyboard::Down) expMenu.MoveDown();
                if (event.key.code == Keyboard::Return) {
                    switch (expMenu.getSelectedMenuNumber()) {
                    case 0: forest.dig(player, window, font); break;
                    case 1: desert.dig(player, window, font); break;
                    case 2: ocean.dig(player, window, font); break;
                    case 3: return;
                    }

                    if (player.getFood() <= 0) {
                        ShowLoseScreen(window, font);
                        return;
                    }
                }
            }
        }
        window.clear();
        window.draw(background);
        window.draw(balanceText);
        expMenu.draw();
        window.display();
    }
}

void ShowBaseMenu(RenderWindow& window, Font& font) {
    Texture baseTexture;
    baseTexture.loadFromFile("base_bg.jpg");
    Sprite background(baseTexture);

    sf::String menuItems[] = { L"Store", L"Expedition", L"Museum", L"Exit" };
    game::GameMenu baseMenu(&window, window.getSize().x / 2, 300, 4, menuItems, 60, 100);
    baseMenu.setColorTextMenu(Color::White, Color::Yellow, Color::Black);
    baseMenu.AlignMenu(2);

    bool inBase = true;
    while (inBase && window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyReleased) {
                if (event.key.code == Keyboard::Up) baseMenu.MoveUp();
                if (event.key.code == Keyboard::Down) baseMenu.MoveDown();
                if (event.key.code == Keyboard::Return) {
                    switch (baseMenu.getSelectedMenuNumber()) {
                    case 0: store.ShowStoreMenu(player, window, font, Museum); break;
                    case 1: ShowExpeditionMenu(window, font); break;
                    case 2: museum.Show(window, font, Museum); break;
                    case 3:
                        player.SaveToFile("save.txt", Museum);
                        return;
                    }
                }
            }
        }
        window.clear();
        window.draw(background);
        baseMenu.draw();
        window.display();
    }
}

void ShowMainMenu(RenderWindow& window, Font& font) {
    Texture bgTexture;
    bgTexture.loadFromFile("menu_bg.jpg");
    Sprite background(bgTexture);

    Text title("Little dinosaurs", font, 100);
    title.setFillColor(Color(237, 147, 0));
    title.setOutlineThickness(3);
    title.setOutlineColor(Color::Black);
    title.setPosition(window.getSize().x / 2 - 300, 150);

    String menuItems[] = { L"New game", L"Continue your game", L"Exit" };
    game::GameMenu menu(&window, window.getSize().x / 2, 300, 3, menuItems, 60, 100);
    menu.setColorTextMenu(Color(237, 147, 0), Color::Red, Color::Black);
    menu.AlignMenu(2);

    bool inMenu = true, startGame = false;
    while (inMenu && window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::KeyReleased) {
                if (event.key.code == Keyboard::Up) menu.MoveUp();
                if (event.key.code == Keyboard::Down) menu.MoveDown();
                if (event.key.code == Keyboard::Return) {
                    switch (menu.getSelectedMenuNumber()) {
                    case 0:
                        DeleteSaveFile();
                        player = Player();
                        Museum.clear();
                        startGame = true;
                        inMenu = false;
                        break;
                    case 1:
                        if (FileExists("save.txt")) {
                            player.loadFromFile("save.txt", Museum);
                            startGame = true;
                            inMenu = false;
                        }
                        else {
                            Text errorMsg("No save file found!", font, 50);
                            errorMsg.setFillColor(Color::Red);
                            errorMsg.setPosition(window.getSize().x / 2 - errorMsg.getLocalBounds().width / 2,
                                window.getSize().y / 2 + 150);

                            window.clear();
                            window.draw(background);
                            window.draw(title);
                            menu.draw();
                            window.draw(errorMsg);
                            window.display();
                            sf::sleep(sf::seconds(2));
                        }
                        break;
                    case 2: window.close(); return;
                    }
                }
            }
        }
        window.clear();
        window.draw(background);
        window.draw(title);
        menu.draw();
        window.display();
    }

    if (startGame) ShowBaseMenu(window, font);
}

int main() {
    RenderWindow window(VideoMode(2175, 1306), "Little dinosaurs");
    window.setMouseCursorVisible(false);

    Font font;
    if (!font.loadFromFile("Comic Sans MS.ttf")) return -1;

    while (window.isOpen()) {
        ShowMainMenu(window, font);
    }
    return 0;
}