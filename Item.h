#pragma once
#include "GamesEngineeringBase.h"
#include "GameState.h"

class Hero;
class BulletManager;

class Item {
public:
    Item();

    void spawnAt(int px, int py, const std::string& filename = "Resources/item0.png");
    void deactivate();
    bool isActive() const;
    bool collide(const Hero& hero) const;
    void draw(GamesEngineeringBase::Window& canvas, float camX, float camY) const;

    // Save/Load methods
    void saveState(ItemSaveData& data) const;
    void loadState(const ItemSaveData& data);

    float getDuration() const;
    float getX() const { return x; }
    float getY() const { return y; }
    void setActive(bool a) { active = a; }

private:
    float x = 0.0f;
    float y = 0.0f;
    float duration = 5.0f;
    bool active = false;
    GamesEngineeringBase::Image image;
};

class ItemManager {
public:
    static const int maxItems = 10;

    ItemManager();

    void init(int mapPixelW, int mapPixelH);
    void update(Hero& hero, float deltaTime, BulletManager& bm);
    void draw(GamesEngineeringBase::Window& canvas, float camX, float camY) const;

    void spawnItemRandom(Hero& hero, const std::string& filename = "Resources/item0.png");
    void spawnItemAt(int px, int py, const std::string& filename = "Resources/item0.png");

    // Save/Load methods
    void saveState(SaveData& data) const;
    void loadState(const SaveData& data);

    void setSpawnTimer(float st) { spawnTimer = st; }
    void setNextSpawnTime(float nst) { nextSpawnTime = nst; }
    void setBuffActive(bool ba) { buffActive = ba; }
    void setBuffTimer(float bt) { buffTimer = bt; }

    bool getBuffActive() { 
        return buffActive;
    }
    float getBuffTimer() const { 
        return buffTimer;
    }

private:
    Item items[maxItems];
    int itemCount = 0;

    int mapW = 0, mapH = 0;
    float spawnTimer = 0.0f;
    float nextSpawnTime = 6.0f;

    bool buffActive = false;
    float buffTimer = 0.0f;

    float speedMultiplier = 2.0f;
};