#pragma once
#include <SFML/Graphics.hpp>

class CGameObject {
protected:
    float x;
    float y;
    float width;
    float height;

    sf::Sprite* sprite;

public:
    CGameObject(float startX, float startY, float w, float h);

    virtual ~CGameObject();

    virtual void draw(sf::RenderWindow& window, float cameraY);
    sf::FloatRect getBounds() const {
        return sf::FloatRect({ x, y }, { width, height });
    }
};