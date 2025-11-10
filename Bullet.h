#pragma once
#include <iostream>
#include "GamesEngineeringBase.h"
using namespace std;

class Bullet {
    GamesEngineeringBase::Image image;
    float x, y;
    float dx, dy;
    float speed;

    bool active;
    int owner; // 0 = Hero, 1 = Enemy

public:
    Bullet() : x(0), y(0), dx(0), dy(0), speed(0), active(false), owner(0) {}

    void init(float startX, float startY, float targetX, float targetY, float spd, const string& filename, int bulletOwner) {
        x = startX;
        y = startY;
        speed = spd;
        owner = bulletOwner;        
        active = true;

        image.load(filename);

        float deltaX = targetX - x;
        float deltaY = targetY - y;
        //Direction length
        float len = sqrt(deltaX * deltaX + deltaY * deltaY);

        if (len > 0.01f) {
            //displacement per unit time
            dx = deltaX / len * speed;
            dy = deltaY / len * speed;
        }
        else {
            dx = dy = 0;
        }
    }

    void update(float dt, bool infiniteMap = false) {
        if (!active) return;

        x += dx * dt;
        y += dy * dt;


        //Maximum flight duration to prevent bullets from permanently remaining
        static float maxFlightTime = 10.0f;
        static float flightTime = 0.0f;
        flightTime += dt;
        if (flightTime > maxFlightTime) {
            active = false;
            flightTime = 0.0f;
        }
    }

    void draw(GamesEngineeringBase::Window& canvas, int camX, int camY) {
        if (!active) return;
        int drawX = (int)(x - camX);
        int drawY = (int)(y - camY);
        for (int m = 0; m < (int)image.height; m++)
            for (int n = 0; n < (int)image.width; n++)
                if (image.alphaAtUnchecked(n, m) > 0)
                    canvas.draw(drawX + n, drawY + m, image.atUnchecked(n, m));
    }

    bool collides(float tx, float ty, int tw, int th) const {
        return active && (x < tx + tw) && (x + image.width > tx) && (y < ty + th) && (y + image.height > ty);
    }

    bool isActive() const { return active; }

    int getOwner() const { return owner; }

    void deactivate() { active = false; }

    float getX() const { return x; }
    float getY() const { return y; }
};