#include <iostream>
#include <cmath>
#include <cstdlib>
#include "Item.h"
#include "Hero.h"
#include "BulletManager.h"

Item::Item() {}

void Item::spawnAt(int px, int py, const std::string& filename)
{
    image.load(filename);
    x = static_cast<float>(px);
    y = static_cast<float>(py);
    active = true;
}

//Control whether the prop is in an activated state
void Item::deactivate()
{
    active = false;
}

bool Item::isActive() const
{
    return active;
}
//Circular collision
bool Item::collide(const Hero& hero) const
{
    if (!active) return false;

    float hx = hero.getX() + hero.getWidth() * 0.5f;
    float hy = hero.getY() + hero.getHeight() * 0.5f;
    float ix = this->x + image.width * 0.5f;
    float iy = this->y + image.height * 0.5f;

    float dx = ix - hx;
    float dy = iy - hy;
    float sumR = hero.getWidth() * 0.4f + image.width * 0.4f;

    return dx * dx + dy * dy < sumR * sumR;
}

void Item::draw(GamesEngineeringBase::Window& canvas, float camX, float camY) const
{
    if (!active) return;

    int drawX = static_cast<int>(x - camX);
    int drawY = static_cast<int>(y - camY);

    for (unsigned int m = 0; m < image.height; ++m)
        if (drawY + m >= 0 && drawY + m < canvas.getHeight())
            for (unsigned int n = 0; n < image.width; ++n)
                if (drawX + n >= 0 && drawX + n < canvas.getWidth())
                    if (image.alphaAtUnchecked(n, m) > 0)
                        canvas.draw(drawX + n, drawY + m, image.atUnchecked(n, m));
}

//return the duration of the item effect
float Item::getDuration() const
{
    return duration;
}

void Item::saveState(ItemSaveData& data) const {
    data.x = x;
    data.y = y;
    data.active = active;
}

void Item::loadState(const ItemSaveData& data) {
    x = data.x;
    y = data.y;
    active = data.active;

    if (active) {
        image.load("Resources/item0.png");
    }
}

ItemManager::ItemManager()
{
    itemCount = 0;
}

void ItemManager::init(int mapPixelW, int mapPixelH)
{
    mapW = mapPixelW;
    mapH = mapPixelH;
    buffActive = false;
    buffTimer = 0;
    spawnTimer = 0;
    nextSpawnTime = 5.0f; //First generation interval

    for (int i = 0; i < maxItems; ++i)
        items[i].deactivate();
}

void ItemManager::spawnItemAt(int px, int py, const std::string& filename)
{
    for (int i = 0; i < maxItems; ++i)
    {
        if (!items[i].isActive())
        {
            items[i].spawnAt(px, py, filename);
            itemCount = (itemCount > i + 1) ? itemCount : (i + 1);
            std::cout << "[ItemManager] Spawn item at: " << px << ", " << py << "\n";
            return;
        }
    }
}

void ItemManager::spawnItemRandom(Hero& hero, const std::string& filename) {
    float angle = static_cast<float>(rand()) / RAND_MAX * 2 * 3.14159f;
    float distance = 200.0f + (float)(rand() % 300);
    int x = (int)(hero.getX() + cosf(angle) * distance);
    int y = (int)(hero.getY() + sinf(angle) * distance);
    spawnItemAt(x, y, filename);
}

//Generate new items, pick up detection, and Buff timing
void ItemManager::update(Hero& hero, float deltaTime, BulletManager& bm)
{
    spawnTimer += deltaTime;

    //Regularly generate new items
    if (spawnTimer >= nextSpawnTime)
    {
        spawnItemRandom(hero);
        spawnTimer = 0;
        nextSpawnTime = 8.0f + rand() % 5;
    }

    //Check hero pick-up
    for (int i = 0; i < itemCount; ++i)
    {
        if (!items[i].isActive()) continue;

        if (items[i].collide(hero))
        {
            float effectDur = items[i].getDuration();
            items[i].deactivate();

            buffActive = true;
            buffTimer = effectDur;

            //bullet speed boost effect
            bm.setBulletSpeedMultiplier(speedMultiplier);

            std::cout << "[ItemManager] Hero picked item, buff +" << speedMultiplier << "x for " << effectDur << " sec\n";
            break;
        }
    }

    //Buff duration
    if (buffActive)
    {
        buffTimer -= deltaTime;
        if (buffTimer <= 0)
        {
            buffActive = false;
            bm.setBulletSpeedMultiplier(1.0f);
            std::cout << "[ItemManager] Buff finished\n";
        }
    }
}

void ItemManager::draw(GamesEngineeringBase::Window& canvas, float camX, float camY) const
{
    for (int i = 0; i < itemCount; ++i)
        items[i].draw(canvas, camX, camY);
}

void ItemManager::saveState(SaveData& data) const {
    data.itemCount = itemCount;
    if (itemCount > 0) {
        data.items = new ItemSaveData[itemCount];
        for (int i = 0; i < itemCount; i++) {
            items[i].saveState(data.items[i]);
        }
    }
    data.itemSpawnTimer = spawnTimer;
    data.itemNextSpawnTime = nextSpawnTime;
    data.itemBuffActive = buffActive;
    data.itemBuffTimer = buffTimer;
}

void ItemManager::loadState(const SaveData& data) {
    itemCount = data.itemCount;

    if (data.items && data.itemCount > 0) {
        for (int i = 0; i < data.itemCount && i < maxItems; i++) {
            items[i].loadState(data.items[i]);
        }
    }

    spawnTimer = data.itemSpawnTimer;
    nextSpawnTime = data.itemNextSpawnTime;
    buffActive = data.itemBuffActive;
    buffTimer = data.itemBuffTimer;
}