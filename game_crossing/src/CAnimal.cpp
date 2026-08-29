#include "../include/CAnimal.h"

CAnimal::CAnimal(float startX, float startY, float w, float h, float speed, direction dir)
    : CObstacle(startX, startY, w, h, speed, dir) {
}
