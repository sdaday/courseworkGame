#pragma once
#include "Hero.h"
#include "Enemy.h"
#include "BulletManager.h"

class Collision {
public:
    //The collision between heroes and enemies
    static bool unitCollisions(const Hero& hero, const Enemy& enemy) {
        float hx = hero.getX() + hero.getWidth() * 0.5f;
        float hy = hero.getY() + hero.getHeight() * 0.5f;
        float ex = enemy.getX() + enemy.getWidth() * 0.5f;
        float ey = enemy.getY() + enemy.getHeight() * 0.5f;

        float dx = hx - ex;
        float dy = hy - ey;

        float sumR = hero.getWidth() * 0.35f + enemy.getWidth() * 0.35f;

        return dx * dx + dy * dy < sumR * sumR;
    }

    static void bulletCollisions(Hero& hero, EnemySet& enemySet, BulletManager& bulletManager)
    {
        Bullet** bullets = bulletManager.getBullets();
        int bulletCount = bulletManager.getBulletCount();

        //hero bullets hit enemies
        for (int i = 0; i < enemySet.getCount(); i++) {
            Enemy& enemy = enemySet.getEnemy(i);
            if (!enemy.isValid()) continue;

            for (int j = 0; j < bulletCount; j++) {
                Bullet* bullet = bullets[j];
                if (!bullet || !bullet->isActive()) continue;
                if (bullet->getOwner() != 0) continue;

                if (bullet->collides(enemy.getX(), enemy.getY(), enemy.getWidth(), enemy.getHeight())) {
                    enemy.takeDamage(5);
                    bullet->deactivate();
                }
            }
        }

        //Enemy bullets hit hero
        for (int j = 0; j < bulletCount; j++) {
            Bullet* bullet = bullets[j];
            if (!bullet || !bullet->isActive()) continue;
            if (bullet->getOwner() != 1) continue;

            if (bullet->collides(hero.getX(), hero.getY(), hero.getWidth(), hero.getHeight())) {
                hero.takeDamage(5);
                bullet->deactivate();
            }
        }
    }
};