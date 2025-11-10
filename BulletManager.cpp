#include "BulletManager.h"
#include <iostream>

void BulletManager::fire(float startX, float startY, float targetX, float targetY, float speed, const std::string& filename, int owner)
{
    for (int i = 0; i < capacity; i++) {
        if (!bullets[i]->isActive()) {

            //Initialize the direction of motion, starting point, target, texture, and owner of the bullet
            bullets[i]->init(startX, startY, targetX, targetY, speed * bulletSpeedMultiplier, filename, owner);

            //Count the current number of activated bullets
            activeCount++;
            break;

        }
    }
}

void BulletManager::update(float dt, Hero& hero, EnemySet& enemies, bool infiniteMap) {

    //Recount the number of activated bullets per frame
    activeCount = 0;

    for (int i = 0; i < capacity; i++) {
        if (bullets[i]->isActive()) {
            //Update bullet position and status based on time dt
            bullets[i]->update(dt, infiniteMap);

            if (bullets[i]->isActive()) {
                activeCount++;
            }
        }
    }
}

void BulletManager::draw(GamesEngineeringBase::Window& canvas, int camX, int camY) {

    for (int i = 0; i < capacity; i++) {
        if (bullets[i]->isActive()) {

            //Camera offset (camX, camY)
            bullets[i]->draw(canvas, camX, camY);
        }
    }
}