#include "CGameObstacle.h"


bool CObstacle::isOffScreen() const {

    if (dir == LEFT && (x + width) < Grid::GRID_LEFT) {
        return true;
    }

    if (dir == RIGHT && x > Grid::GRID_RIGHT) {
        return true;
    }
    return false;
}

void CObstacle::updateAnimation(float dt) {
    if (!sprite || totalFrames <= 1) return;

    animTimer += dt;
    if (animTimer >= frameDuration) {
        animTimer -= frameDuration;
        currentFrame = (currentFrame + 1) % totalFrames;

        int col = currentFrame % frameCols;
        int row = currentFrame / frameCols;


        sprite->setTextureRect(sf::IntRect(
            { col * frameWidth, row * frameHeight },
            { frameWidth, frameHeight }
        ));
    }
}