
#include "Menu.h"

#include <iostream>

Menu::Menu()
{
    // Load font
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cerr << "Error: Could not load menu font.\n";
        return;
    }

    fontLoaded = true;

    // Game title
    title = std::make_unique<sf::Text>(font, "PAC-MAN", 55);

    title->setFillColor(sf::Color::Yellow);
    title->setPosition(sf::Vector2f(185.0f, 130.0f));

    // Menu options
    options[0] = std::make_unique<sf::Text>(
        font, "New Game", 28
    );

    options[1] = std::make_unique<sf::Text>(
        font, "Continue", 28
    );

    options[2] = std::make_unique<sf::Text>(
        font, "Exit", 28
    );

    // Position menu options
    for (int i = 0; i < 3; i++)
    {
        options[i]->setPosition(
            sf::Vector2f(215.0f, 300.0f + i * 65.0f)
        );
    }

    // Status message
    statusMessage = std::make_unique<sf::Text>(
        font, "", 20
    );

    statusMessage->setFillColor(sf::Color::Red);
    statusMessage->setPosition(sf::Vector2f(150.0f, 520.0f));
}


void Menu::handleInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Up)
    {
        selectedOption--;

        if (selectedOption < 0)
            selectedOption = 2;
    }

    else if (key == sf::Keyboard::Key::Down)
    {
        selectedOption++;

        if (selectedOption > 2)
            selectedOption = 0;
    }
}


void Menu::draw(sf::RenderWindow& window)
{
    if (!fontLoaded)
    {
        return;
    }

    // Draw title
    window.draw(*title);

    // Draw menu options
    for (int i = 0; i < 3; i++)
    {
        if (i == selectedOption)
        {
            options[i]->setFillColor(sf::Color::Yellow);
        }
        else
        {
            options[i]->setFillColor(sf::Color::White);
        }

        window.draw(*options[i]);
    }

    // Draw status message if one exists
    if (statusMessage && !statusMessage->getString().isEmpty())
    {
        window.draw(*statusMessage);
    }
}


int Menu::getSelectedOption() const
{
    return selectedOption;
}


void Menu::showMessage(const std::string& message)
{
    if (statusMessage)
        statusMessage->setString(message);
}


void Menu::clearMessage()
{
    if (statusMessage)
        statusMessage->setString("");
}
