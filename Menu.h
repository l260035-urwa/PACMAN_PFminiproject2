
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

class Menu
{
private:
    int selectedOption = 0;

    sf::Font font;

    std::unique_ptr<sf::Text> title;

    std::unique_ptr<sf::Text> options[3];

    std::unique_ptr<sf::Text> statusMessage;

    bool fontLoaded = false;

public:
    Menu();

    void handleInput(sf::Keyboard::Key key);

    void draw(sf::RenderWindow& window);

    int getSelectedOption() const;

    void showMessage(const std::string& message);

    void clearMessage();
};
