#pragma once
#include <iostream>
#include "GamesEngineeringBase.h"
#include "GameState.h"
#include "Hero.h"
#include "BulletManager.h"

using namespace std;

class Hero;

const int enemyNum = 5;

class Enemy {
    GamesEngineeringBase::Image image;
    float x, y;
    int hp;
    float speed;
    int type; //Enemy type (0–4)
    bool valid;
    BulletManager* bulletManager;
    float attackCooldown = 0.0f;

public:
    Enemy() : valid(false), bulletManager(nullptr) {}
    void load(GamesEngineeringBase::Window& canvas, const string& filename, int mapW, int mapH, int enemyType, BulletManager* bm, float playerX, float playerY, bool infiniteMap = false);
    void update(Hero& hero, float difficulty, float deltaTime, BulletManager* bulletManager, int mapW, int mapH, bool infiniteMap = false);
    void draw(GamesEngineeringBase::Window& canvas, int camX, int camY);

    void setPosition(float nx, float ny) { x = nx; y = ny; }

    void takeDamage(int dmg) { 
        if (valid) {
        hp -= dmg; if (hp <= 0) valid = false;
        } 
    }


    bool isValid() const { return valid; }
    float getX() const { return x; }
    float getY() const { return y; }
    int getType() const { return type; }
    int getWidth() const { return image.width; }
    int getHeight() const { return image.height; }
    int getHP() const { return hp; }
    void setHP(int newHP) { hp = newHP; }
    void setValid(bool v) { valid = v; }
    void setType(int t) { type = t; }
    void setSpeed(float s) { speed = s; }
    void setAttackCooldown(float ac) { attackCooldown = ac; }

    void saveState(EnemySaveData& data) const;
    void loadState(const EnemySaveData& data);
};

class EnemySet {
    Enemy** enemies;
    int count;
    int capacity; //maximum number of enemies
    int mapW, mapH;
    float elapsedTime;
    float nextGenTime;
    int genIndex;
    bool gameEnded;

public:
    EnemySet() : enemies(nullptr), count(0), capacity(0), elapsedTime(0), nextGenTime(0), genIndex(0), gameEnded(false) {}
    ~EnemySet() {
        if (enemies) {
            for (int i = 0; i < capacity; i++) 
                delete enemies[i];
            delete[] enemies;
        }
    }

    void init(int mw, int mh);
    void update(GamesEngineeringBase::Window& canvas, Hero& hero, float deltaTime, BulletManager& bulletManager, int mapW, int mapH, bool infiniteMap = false);
    void draw(GamesEngineeringBase::Window& canvas, int camX, int camY);

    void saveState(SaveData& data) const;
    void loadState(const SaveData& data, GamesEngineeringBase::Window& canvas, BulletManager& bulletManager, Hero& hero, bool infiniteMap);

    int getCount() const { return count; }
    Enemy& getEnemy(int idx) { return *enemies[idx]; }

    void setElapsedTime(float et) {
        elapsedTime = et; 
    }
    void setNextGenTime(float ngt) {
        nextGenTime = ngt; 
    }

    void setGenIndex(int gi) { genIndex = gi; }
    void setGameEnded(bool ge) { gameEnded = ge; }

    //Dynamically add new enemies.If the capacity is exceeded, automatically expand to twice
    void addEnemy(Enemy* enemy) {
        if (count >= capacity) {

            int newCapacity = capacity == 0 ? 10 : capacity * 2;
            Enemy** newEnemies = new Enemy * [newCapacity];

            for (int i = 0; i < capacity; i++) {
                newEnemies[i] = enemies[i];
            }
            for (int i = capacity; i < newCapacity; i++) {
                newEnemies[i] = new Enemy();
            }
            delete[] enemies;
            enemies = newEnemies;
            capacity = newCapacity;
        }
        enemies[count++] = enemy;
    }
};