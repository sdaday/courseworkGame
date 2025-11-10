#pragma once

#include <iostream>
#include "Bullet.h"
using namespace std;

class Hero;
class EnemySet;

class BulletManager {
    Bullet** bullets;
    int capacity; //Bullet pool capacity
    int activeCount; //number of activated bullets
    float bulletSpeedMultiplier = 1.0f;

public:
    BulletManager() : bullets(nullptr), capacity(0), activeCount(0) {
        capacity = 200;
        bullets = new Bullet * [capacity];
        for (int i = 0; i < capacity; i++) {
            bullets[i] = new Bullet();
        }
        activeCount = 0;
    }

    ~BulletManager() {
        if (bullets) {
            for (int i = 0; i < capacity; i++)
                delete bullets[i];
            delete[] bullets;
        }
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            if (bullets[i]) {
                bullets[i]->deactivate();
            }
        }
        activeCount = 0;
    }

    //Dynamically adjust bullet speed multiplier can be used for item and difficulty changes
    void setBulletSpeedMultiplier(float m) {
        bulletSpeedMultiplier = m;
    }

    void fire(float startX, float startY, float targetX, float targetY, float speed, const string& filename, int owner);
    void update(float dt, Hero& hero, EnemySet& enemies, bool infiniteMap = false);
    void draw(GamesEngineeringBase::Window& canvas, int camX, int camY);

    Bullet** getBullets() { return bullets; }
    int getBulletCount() const { return activeCount; }
    int getCapacity() const { return capacity; }
};