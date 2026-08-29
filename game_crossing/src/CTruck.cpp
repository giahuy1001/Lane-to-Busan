#include "CTruck.h"
#include <SFML/Graphics.hpp>

static sf::Texture& getTruckTexture(direction dir) {
    static sf::Texture tRight, tLeft;
    static bool loaded = false;
    if (!loaded) {
        tRight.loadFromFile("assets/obstacles/Ambulance1.png");
        tLeft.loadFromFile("assets/obstacles/Ambulance2.png");
        loaded = true;
    }
    return (dir == RIGHT) ? tRight : tLeft;
}

CTruck::CTruck(float startX, float startY, direction dir)
    : CVehicle(startX, startY, 150.0f, 70.0f, 400.0f, dir) {

    sf::Texture& tex = getTruckTexture(dir);
    sprite = new sf::Sprite(tex);

    totalFrames = 12;
    frameCols = 4;
    frameWidth = static_cast<int>(tex.getSize().x / 4);
    frameHeight = static_cast<int>(tex.getSize().y / 3);

    sprite->setTextureRect(sf::IntRect({ 0, 0 }, { frameWidth, frameHeight }));


    float visualWidth = 200.0f;
    float visualHeight = 180.0f;
    sprite->setScale({ visualWidth / static_cast<float>(frameWidth), visualHeight / static_cast<float>(frameHeight) });

    float scaleX = visualWidth / static_cast<float>(frameWidth);
    float scaleY = visualHeight / static_cast<float>(frameHeight);
    sprite->setOrigin({ 25.0f / scaleX, 60.0f / scaleY });

    frameDuration = 0.08f;
}


void CTruck::move(float dt) {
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

    updateAnimation(dt);
}