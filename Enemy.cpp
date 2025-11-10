#include "Enemy.h"
#include "Collision.h"
#include <ctime>

void Enemy::saveState(EnemySaveData& data) const {
    data.x = x;
    data.y = y;
    data.hp = hp;
    data.speed = speed;
    data.type = type;
    data.valid = valid;
    data.attackCooldown = attackCooldown;
}

void Enemy::loadState(const EnemySaveData& data) {
    x = data.x;
    y = data.y;
    hp = data.hp;
    speed = data.speed;
    type = data.type;
    valid = data.valid;
    attackCooldown = data.attackCooldown;

    std::string filename = "Resources/npc" + std::to_string(type) + ".png";
    image.load(filename);
}

void EnemySet::saveState(SaveData& data) const {
    data.enemyCount = count;
    if (count > 0) {
        data.enemies = new EnemySaveData[count];
        for (int i = 0; i < count; i++) {
            if (enemies[i]) {
                enemies[i]->saveState(data.enemies[i]);
            }
        }
    }
    data.enemyElapsedTime = elapsedTime;
    data.enemyNextGenTime = nextGenTime;
    data.enemyGenIndex = genIndex;
    data.enemyGameEnded = gameEnded;
}

void EnemySet::loadState(const SaveData& data, GamesEngineeringBase::Window& canvas, BulletManager& bulletManager, Hero& hero, bool infiniteMap) {
    for (int i = 0; i < count; i++) {
        delete enemies[i];
    }
    count = 0;

    if (data.enemies && data.enemyCount > 0) {
        for (int i = 0; i < data.enemyCount; i++) {
            if (count < capacity) {
                Enemy* enemy = new Enemy();
                enemy->loadState(data.enemies[i]);
                enemies[count++] = enemy;
            }
        }
    }

    elapsedTime = data.enemyElapsedTime;
    nextGenTime = data.enemyNextGenTime;
    genIndex = data.enemyGenIndex;
    gameEnded = data.enemyGameEnded;
}

void Enemy::load(GamesEngineeringBase::Window& canvas, const string& filename, int mapW, int mapH, int enemyType, BulletManager* bm, float playerX, float playerY, bool infiniteMap) {
    image.load(filename);
    type = enemyType;
    valid = true;
    bulletManager = bm;

    switch (type) {
    case 0: hp = 10; speed = 1.0f; break;
    case 1: hp = 15; speed = 1.5f; break;
    case 2: hp = 15; speed = 2.0f; break;
    case 3: hp = 20; speed = 2.0f; break;
    case 4: hp = 10; speed = 0.0f; break; //static shooter
    }

    attackCooldown = 1.0f;

    if (infiniteMap) {
        //random angle
        float angle = static_cast<float>(rand()) / RAND_MAX * 2 * 3.14159f;
        //random distance
        float distance = 400.0f + static_cast<float>(rand() % 400);
        //Convert direction angle and distance to actual coordinates
        x = playerX + cosf(angle) * distance;
        y = playerY + sinf(angle) * distance;
    }
    else {
        if (type == 4) {
            //static one
            x = static_cast<float>(rand() % (mapW - image.width));
            y = static_cast<float>(rand() % (mapH - image.height));
        }
        else {
            //Randomly generated in four directions of the hero
            int side = rand() % 4;
            switch (side) {
            case 0: x = static_cast<float>(rand() % mapW); y = -static_cast<float>(image.height); break;
            case 1: x = static_cast<float>(rand() % mapW); y = mapH + static_cast<float>(image.height); break;
            case 2: x = -static_cast<float>(image.width); y = static_cast<float>(rand() % mapH); break;
            case 3: x = mapW + static_cast<float>(image.width); y = static_cast<float>(rand() % mapH); break;
            }
        }
    }
}

void Enemy::update(Hero& hero, float difficulty, float deltaTime, BulletManager* bm, int mapW, int mapH, bool infiniteMap) {
    if (!valid) return;

    if (type != 4) {
        //calcualte unit vector pointing to the player
        float dx = hero.getX() - x;
        float dy = hero.getY() - y;
        float len = sqrtf(dx * dx + dy * dy);

        if (len > 0.1f) {
            dx /= len; dy /= len;
            x += dx * speed * difficulty * deltaTime * 60.0f;
            y += dy * speed * difficulty * deltaTime * 60.0f;
        }
    }

    if (type == 4 && bm) {
        float dx = hero.getX() - x;
        float dy = hero.getY() - y;
        float distance = sqrtf(dx * dx + dy * dy);
        float attackRange = 600.0f;

        if (distance <= attackRange) {
            attackCooldown -= deltaTime;
            if (attackCooldown <= 0.0f) {
                bm->fire(x + image.width / 2, y + image.height / 2, //bullet start position
                    hero.getX() + hero.getWidth() / 2, //target position
                    hero.getY() + hero.getHeight() / 2,
                    300.0f, "Resources/attack1.png", 1); //speed, sprite, owner= 1(Enemy)
                attackCooldown = 1.0f;
            }
        }
    }

    if (!infiniteMap) {
        if (x < -100 || y < -100 || x > mapW + 100 || y > mapH + 100) {
            valid = false;
        }
    }
}

void Enemy::draw(GamesEngineeringBase::Window& canvas, int camX, int camY) {
    if (!valid) return;
    int drawX = static_cast<int>(x - camX);
    int drawY = static_cast<int>(y - camY);

    for (int m = 0; m < static_cast<int>(image.height); m++)
        if (drawY + m >= 0 && drawY + m < static_cast<int>(canvas.getHeight()))
            for (int n = 0; n < static_cast<int>(image.width); n++)
                if (drawX + n >= 0 && drawX + n < static_cast<int>(canvas.getWidth()))
                    if (image.alphaAtUnchecked(n, m) > 0)
                        canvas.draw(drawX + n, drawY + m, image.atUnchecked(n, m));
}

void EnemySet::init(int mw, int mh) {
    mapW = mw;
    mapH = mh;
    count = 0; elapsedTime = 0; nextGenTime = 0; genIndex = 0;
    gameEnded = false;

    if (enemies) {
        for (int i = 0; i < capacity; i++) {
            delete enemies[i];
        }
        delete[] enemies;
    }

    capacity = 200;
    enemies = new Enemy * [capacity];
    for (int i = 0; i < capacity; i++) {
        enemies[i] = new Enemy();
    }

    srand((unsigned int)(time(nullptr)));
}

void EnemySet::update(GamesEngineeringBase::Window& canvas, Hero& hero, float deltaTime, BulletManager& bulletManager, int mapW, int mapH, bool infiniteMap) {
    if (gameEnded) return;
    elapsedTime += deltaTime;
    float difficulty = 1.0f + (elapsedTime / 60.0f);

    if (elapsedTime >= nextGenTime && count < capacity) {
        int type = rand() % 5;
        Enemy* newEnemy = new Enemy();
        newEnemy->load(canvas, "Resources/npc" + to_string(type) + ".png", mapW, mapH, type, &bulletManager, hero.getX(), hero.getY(), infiniteMap);
        addEnemy(newEnemy);

        // Next generate interval shrinks over time, floored at 0.8s
        nextGenTime += (0.8f > (3.0f - (elapsedTime / 60.0f)) ? 0.8f : (3.0f - (elapsedTime / 60.0f)));
    }

    for (int i = 0; i < count; i++) {
        if (enemies[i] && enemies[i]->isValid()) {
            enemies[i]->update(hero, difficulty, deltaTime, &bulletManager, mapW, mapH, infiniteMap);

            if (Collision::unitCollisions(hero, *enemies[i])) {
                hero.takeDamage(5);

                //calcualte the direction of the enemy relative to the hero
                float dx = hero.getX() - enemies[i]->getX();
                float dy = hero.getY() - enemies[i]->getY();
                float len = sqrtf(dx * dx + dy * dy);

                float requiredDist = (hero.getWidth() / 3.0f) + (enemies[i]->getWidth() / 3.0f);
                if (len > 0.01f) {
                    dx /= len;
                    dy /= len;
                    //Set the enemy's position in the opposite direction of the hero, just in contact.
                    enemies[i]->setPosition(hero.getX() - dx * requiredDist, hero.getY() - dy * requiredDist);
                }
            }
        }
    }
}

void EnemySet::draw(GamesEngineeringBase::Window& canvas, int camX, int camY) {
    for (int i = 0; i < count; i++) {
        if (enemies[i] && enemies[i]->isValid()) {
            enemies[i]->draw(canvas, camX, camY);
        }
    }
}