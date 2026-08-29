#include "CCar.h"
#include <SFML/Graphics.hpp>

static sf::Texture& getCarTexture(direction dir) {
    static sf::Texture tRight, tLeft;
    static bool loaded = false;
    if (!loaded) {
        tRight.loadFromFile("assets/obstacles/Car1.png");
        tLeft.loadFromFile("assets/obstacles/Car2.png");
        loaded = true;
    }
    return (dir == RIGHT) ? tRight : tLeft;
}

CCar::CCar(float startX, float startY, direction dir)
    : CVehicle(startX, startY, 80.0f, 50.0f, 350.0f, dir) {

    sf::Texture& tex = getCarTexture(dir);
    sprite = new sf::Sprite(tex);

    totalFrames = 1;
    frameCols = 1;
    frameWidth = static_cast<int>(tex.getSize().x);
    frameHeight = static_cast<int>(tex.getSize().y);

    sprite->setScale({ width / static_cast<float>(frameWidth), height / static_cast<float>(frameHeight) });
    frameDuration = 0.05f; 
}

void CCar::move(float dt) {
    if (getStoppingStatus()) {
        return;
    }

    float currentSpeed = speed * speedMultiplier;

    if (dir == RIGHT) {
        x += currentSpeed * dt;
    }
    else {
        x -= currentSpeed * dt;
    }
}