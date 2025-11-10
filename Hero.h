#pragma once
#include <iostream>
#include "GamesEngineeringBase.h"
#include "Tiles.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "Item.h"
using namespace std;

class EnemySet;

class Hero {
    GamesEngineeringBase::Image image;
    float x, y;
    int hp = 50;
    float damageCooldown = 0.0f;
    float attackCooldown = 0.0f;
    int score = 0;

    float aoeCooldown = 0.0f;
    static constexpr float AOE_COOLDOWN = 20.0f;
    static constexpr float AOE_RANGE = 200.0f;

    BulletManager* bulletManager = nullptr;
public:
    Hero(GamesEngineeringBase::Window& canvas, const string& filename);
    void update(float dx, float dy, Map& map, EnemySet& enemySet, int mapW, int mapH, float deltaTime);
    void updateInfinite(float dx, float dy, Map& map, float deltaTime);
    void draw(GamesEngineeringBase::Window& canvas, float camX, float camY);
    void takeDamage(int dmg);
    void attack(EnemySet& enemySet, BulletManager& bulletManager, float deltaTime, ItemManager& itemManager);


    float getX() const { return x; }
    float getY() const { return y; }
    int getWidth() const { return image.width; }
    int getHeight() const { return image.height; }
    int getHP() const { return hp; }
    void setPosition(float newX, float newY) { x = newX; y = newY; }
    void setHP(int newHP) { hp = newHP; }
    void setDamageCooldown(float dc) { damageCooldown = dc; }
    void setAttackCooldown(float ac) { attackCooldown = ac; }
    void setScore(int s) { score = s; }

    void addScore(int points) { score += points; }
    int getScore() const { return score; }
    void saveState(SaveData& data) const;
    void loadState(const SaveData& data);


    bool aoe(EnemySet& enemySet, float range = AOE_RANGE);
    float getAoeCooldown() const { return aoeCooldown; }
    void setBulletManager(BulletManager* bm) { bulletManager = bm; }
};