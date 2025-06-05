#pragma once
#include "Loot.h"

class MuseumView {
    sf::Texture museumTexture;
    int currentItemIndex;

public:
    MuseumView() : currentItemIndex(0) {
        museumTexture.loadFromFile("museum_bg.jpg");
    }

    void Show(sf::RenderWindow& window, sf::Font& font, const std::vector<Loot>& Museum) {
        sf::Sprite background(museumTexture);

        sf::Text museumTitle("Museum", font, 60);
        museumTitle.setFillColor(sf::Color::Black);
        museumTitle.setOutlineColor(sf::Color::White);
        museumTitle.setOutlineThickness(2.0f);
        museumTitle.setStyle(sf::Text::Bold);
        museumTitle.setPosition(window.getSize().x / 2 - museumTitle.getLocalBounds().width / 2, 50);
            
        sf::Text controlsText("Left/Right: Navigate | ESC: Exit", font, 34);
        controlsText.setFillColor(sf::Color::Yellow);
        controlsText.setPosition(window.getSize().x / 2 - controlsText.getLocalBounds().width / 2,
            window.getSize().y - 50);

        bool inMuseum = true;
        while (inMuseum && window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    return;
                }

                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape) {
                        inMuseum = false;
                    }
                    else if (event.key.code == sf::Keyboard::Left) {
                        if (!Museum.empty()) {
                            currentItemIndex = (currentItemIndex - 1 + Museum.size()) % Museum.size();
                        }
                    }
                    else if (event.key.code == sf::Keyboard::Right) {
                        if (!Museum.empty()) {
                            currentItemIndex = (currentItemIndex + 1) % Museum.size();
                        }
                    }
                }
            }

            window.clear();
            window.draw(background);
            window.draw(museumTitle);
            window.draw(controlsText);

            if (Museum.empty()) {
                sf::Text emptyText("There's no items in museum", font, 40);
                emptyText.setFillColor(sf::Color::Black);
                emptyText.setOutlineColor(sf::Color::White);
                emptyText.setOutlineThickness(2.0f);
                emptyText.setPosition(window.getSize().x / 2 - emptyText.getLocalBounds().width / 2,
                    window.getSize().y / 2);
                window.draw(emptyText);
            }
            else {
                const Loot& currentItem = Museum[currentItemIndex];
                sf::Text itemNumberText("Item " + std::to_string(currentItemIndex + 1) +
                    " of " + std::to_string(Museum.size()),
                    font, 40);
                itemNumberText.setFillColor(sf::Color::Black);
                itemNumberText.setOutlineColor(sf::Color::White);
                itemNumberText.setOutlineThickness(2.0f);
                itemNumberText.setPosition(window.getSize().x / 2 - itemNumberText.getLocalBounds().width / 2,
                    120);
                window.draw(itemNumberText);
                sf::Sprite itemSprite(currentItem.texture);
                float scale = std::min(800.f / itemSprite.getLocalBounds().width,
                    600.f / itemSprite.getLocalBounds().height);
                itemSprite.setScale(scale, scale);
                itemSprite.setPosition(window.getSize().x / 2 - itemSprite.getGlobalBounds().width / 2,
                    200);
                window.draw(itemSprite);

                std::string info = "Name: " + currentItem.name + "\n" +
                    "Value: " + std::to_string(currentItem.cost) + " euro";

                sf::Text itemInfoText(info, font, 36);
                itemInfoText.setFillColor(sf::Color::Black);
                itemInfoText.setOutlineColor(sf::Color::White);
                itemInfoText.setOutlineThickness(2.0f);
                itemInfoText.setPosition(window.getSize().x / 2 - itemInfoText.getLocalBounds().width / 2,
                    200 + itemSprite.getGlobalBounds().height + 30);
                window.draw(itemInfoText);
            }

            window.display();
        }
    }
};
