#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class CharacterRenderer
{
public:
    static constexpr int kCharacterCount = 4;

    static void loadAssets();
    static int normalizeID(int id);
    static std::string name(int id);

    static void draw(sf::RenderTarget& target, int id, sf::Vector2f center, float radius, int directionRow = 0, int frameCol = 1);
    static void drawDead(sf::RenderTarget& target, int id, sf::Vector2f center, float radius);
};
