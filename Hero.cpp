#include "Hero.h"
#include "Enemy.h"
#include "Collision.h"

Hero::Hero(GamesEngineeringBase::Window& canvas, const string& filename) {
    image.load(filename);
    x = canvas.getWidth() / 2.0f;
    y = canvas.getHeight() / 2.0f;
}

void Hero::saveState(SaveData& data) const {
    data.heroHP = hp;
    data.heroX = x;
    data.heroY = y;
    data.score = score;
}

void Hero::loadState(const SaveData& data) {
    hp = data.heroHP;
    x = data.heroX;
    y = data.heroY;
    score = data.score;
}

////dx, dy are directional increments, deltaTime is the time step
void Hero::update(float dx, float dy, Map& map, EnemySet& enemySet, int mapW, int mapH, float deltaTime) {
    float newX = x + dx;
    float newY = y + dy;

    //Decreased cooldown time (take damage, attack, AOE)
    if (damageCooldown > 0) damageCooldown -= deltaTime;
    if (attackCooldown > 0) attackCooldown -= deltaTime;
    if (aoeCooldown > 0) aoeCooldown -= deltaTime;

    //water tiles collision
    if (!map.isBlocked(newX, y) && 
        !map.isBlocked(newX + image.width - 1, y) &&
        !map.isBlocked(newX, y + image.height - 1) && 
        !map.isBlocked(newX + image.width - 1, y + image.height - 1))
        x = newX;
    if (!map.isBlocked(x, newY) && 
        !map.isBlocked(x + image.width - 1, newY) &&
        !map.isBlocked(x, newY + image.height - 1) && 
        !map.isBlocked(x + image.width - 1, newY + image.height - 1))
        y = newY;
    //boundary control
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x > mapW - image.width) x = static_cast<float>(mapW - image.width);
    if (y > mapH - image.height) y = static_cast<float>(mapH - image.height);
}

void Hero::updateInfinite(float dx, float dy, Map& map, float deltaTime) {
    float newX = x + dx;
    float newY = y + dy;

    if (damageCooldown > 0) damageCooldown -= deltaTime;
    if (attackCooldown > 0) attackCooldown -= deltaTime;
    if (aoeCooldown > 0) aoeCooldown -= deltaTime;

    if (!map.isBlockedInfinite(newX, y) &&
        !map.isBlockedInfinite(newX + image.width - 1, y) &&
        !map.isBlockedInfinite(newX, y + image.height - 1) &&
        !map.isBlockedInfinite(newX + image.width - 1, y + image.height - 1)) 
        x = newX;

    if (!map.isBlockedInfinite(x, newY) &&
        !map.isBlockedInfinite(x + image.width - 1, newY) &&
        !map.isBlockedInfinite(x, newY + image.height - 1) &&
        !map.isBlockedInfinite(x + image.width - 1, newY + image.height - 1)) 
        y = newY;
}

void Hero::draw(GamesEngineeringBase::Window& canvas, float camX, float camY) {
    //minus camera offset
    int drawX = static_cast<int>(x - camX);
    int drawY = static_cast<int>(y - camY);

    for (unsigned int m = 0; m < image.height; m++)
        if (drawY + m >= 0 && drawY + m < canvas.getHeight())
            for (unsigned int n = 0; n < image.width; n++)
                if (drawX + n >= 0 && drawX + n < canvas.getWidth())
                    if (image.alphaAtUnchecked(n, m) > 0)
                        canvas.draw(drawX + n, drawY + m, image.atUnchecked(n, m));

    // Draw Hp Bar
    const int barWidth = image.width;
    const int barHeight = 4;
    const int barOffsetY = -8;
    int barX = drawX + 1;
    int barY = drawY + barOffsetY;
    float healthPercent = static_cast<float>(hp) / 50.0f;
    //Background (white bar)
    for (int y = barY; y < barY + barHeight; y++) {
        for (int x = barX; x < barX + barWidth; x++) {
            if (x >= 0 && x < static_cast<int>(canvas.getWidth()) && y >= 0 && y < static_cast<int>(canvas.getHeight())) {
                canvas.draw(x, y, 255, 255, 255);
            }
        }
    }
    //Current blood(red bar)
    int currentHealthWidth = static_cast<int>(barWidth * healthPercent);
    for (int y = barY; y < barY + barHeight; y++) {
        for (int x = barX; x < barX + currentHealthWidth; x++) {
            if (x >= 0 && x < static_cast<int>(canvas.getWidth()) && y >= 0 && y < static_cast<int>(canvas.getHeight())) {
                canvas.draw(x, y, 255, 0, 0);
            }
        }
    }

    //Border
    for (int x = barX; x < barX + barWidth; x++) {
        if (x >= 0 && x < static_cast<int>(canvas.getWidth()) && barY >= 0 && barY < static_cast<int>(canvas.getHeight())) {
            canvas.draw(x, barY, 255, 255, 255);
        }
        if (x >= 0 && x < static_cast<int>(canvas.getWidth()) && (barY + barHeight - 1) >= 0 && (barY + barHeight - 1) < static_cast<int>(canvas.getHeight())) {
            canvas.draw(x, barY + barHeight - 1, 255, 255, 255);
        }
    }
    for (int y = barY; y < barY + barHeight; y++) {
        if (barX >= 0 && barX < static_cast<int>(canvas.getWidth()) && y >= 0 && y < static_cast<int>(canvas.getHeight())) {
            canvas.draw(barX, y, 255, 255, 255);
        }
        if ((barX + barWidth - 1) >= 0 && (barX + barWidth - 1) < static_cast<int>(canvas.getWidth()) && y >= 0 && y < static_cast<int>(canvas.getHeight())) {
            canvas.draw(barX + barWidth - 1, y, 255, 255, 255);
        }
    }
}

void Hero::takeDamage(int dmg) {
    if (damageCooldown <= 0.0f && hp > 0) {
        hp -= dmg;
        if (hp < 0) hp = 0;
        cout << "Hero HP: " << hp << endl;
        damageCooldown = 0.5f;
    }
}

void Hero::attack(EnemySet& enemySet, BulletManager& bulletManager, float deltaTime, ItemManager& itemManager) {
    attackCooldown -= deltaTime;
    Enemy* nearest = nullptr;
    float minDist = 1000.0f;

    for (int i = 0; i < enemySet.getCount(); i++) {
        Enemy& e = enemySet.getEnemy(i);
        if (!e.isValid()) continue;

        //find nearest enemy
        float dx = e.getX() - x;
        float dy = e.getY() - y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < minDist && dist < 300.0f) {
            minDist = dist;
            nearest = &e;
        }
    }

    if (nearest && attackCooldown <= 0.0f) {
        bulletManager.fire(x + image.width / 2, y + image.height / 2,
            nearest->getX() + nearest->getWidth() / 2,
            nearest->getY() + nearest->getHeight() / 2,
            400.0f, "Resources/attack0.png", 0); 

        //item gain
        attackCooldown = itemManager.getBuffActive() ? 0.5f : 1.0f; //set attack cd
    }
}

bool Hero::aoe(EnemySet& enemySet, float range) {
    if (aoeCooldown > 0.0f) return false;
    cout << "AOE tryCast called, cooldown=" << aoeCooldown << endl;

    const float cx = x + image.width / 2.0f;
    const float cy = y + image.height / 2.0f;
    const float range2 = range * range;
    int count = enemySet.getCount();
    bool hit = false;
    if (count <= 0) {
        cout << "AOE no enemy present." << endl;
        return false;
    }

    int* idxList = new int[count];
    int* hpList = new int[count];
    int validCount = 0;

    //get enemy inthe range
    for (int i = 0; i < count; i++) {
        Enemy& e = enemySet.getEnemy(i);
        if (!e.isValid()) continue;

        float ex = e.getX() + e.getWidth() / 2.0f;
        float ey = e.getY() + e.getHeight() / 2.0f;
        float dx = ex - cx;
        float dy = ey - cy;
        float dist2 = dx * dx + dy * dy;

        if (dist2 <= range2) {
            idxList[validCount] = i;
            hpList[validCount] = e.getHP();
            validCount++;
        }
    }

    if (validCount > 0) {


        // sort by HP
        for (int i = 0; i < validCount - 1; i++) {
            for (int j = 0; j < validCount - i - 1; j++) {
                if (hpList[j] < hpList[j + 1]) {
                    int tmpHP = hpList[j];
                    int tmpIdx = idxList[j];
                    hpList[j] = hpList[j + 1];
                    idxList[j] = idxList[j + 1];
                    hpList[j + 1] = tmpHP;
                    idxList[j + 1] = tmpIdx;
                }
            }
        }

        const int topN = 3;
        for (int i = 0; i < topN && i < validCount; i++) {
            Enemy& e = enemySet.getEnemy(idxList[i]);
            int newHP = e.getHP() - 10;

            if (newHP < 0) newHP = 0;
            e.setHP(newHP);
            hit = true;

            cout << "AOE hit enemy " << idxList[i]
                << " newHP=" << newHP << endl;
        }
        if (hit) {
            aoeCooldown = AOE_COOLDOWN;
            cout << "AOE skill cast successfully, cooldown=" << aoeCooldown << endl;
        }
    }
    else {
        cout << "AOE no target in range." << endl;
    }

    delete[] idxList;
    delete[] hpList;
    return hit;
}


