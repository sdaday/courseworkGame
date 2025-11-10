#include <iostream>
#include "GamesEngineeringBase.h"
#include "Tiles.h"
#include "Hero.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "Collision.h"
#include "Item.h"
#include "Menu.h"
#include "GameState.h"
#include "SaveManager.h"
#include "Font.h"

using namespace std;

class Manager {
    Map& map;
    Hero hero;
    EnemySet enemySet;
    BulletManager bulletManager;
    ItemManager itemManager;
    Menu menu;

    int camX = 0, camY = 0; //Camera position
    int mapW = 0, mapH = 0; //Map pixel size
    int canvasW = 0, canvasH = 0;

    float totalTime = 120.0f;
    float elapsedTime = 0.0f; //Time already running
    bool gameOver = false;

    int score = 0;
    float fps = 0.0f;
    float fpsTimer = 0.0f;
    int frameCount = 0; //Frame rate statistics per second

    LevelType currentLevelType = LevelType::INFINITE_MAP;
    int enemiesDefeated = 0;

public:
    Manager(GamesEngineeringBase::Window& canvas, Map& m) : map(m), hero(canvas, "Resources/hero.png") {
        canvasW = canvas.getWidth();
        canvasH = canvas.getHeight();
        mapW = map.getMapWidth() * map.getTileSize();
        mapH = map.getMapHeight() * map.getTileSize();
        enemySet.init(mapW, mapH);
        itemManager.init(mapW, mapH);
        BulletManager bulletManager;

        //Read the map mode selected from the menu
        currentLevelType = menu.getSelectedLevel();

        if (currentLevelType == LevelType::FINITE_MAP) {
            hero.setPosition(mapW / 2.0f - hero.getWidth() / 2, mapH / 2.0f - hero.getHeight() / 2);
        }
        else {
            hero.setPosition(canvasW / 2.0f, canvasH / 2.0f);
        }
    }

    void update(GamesEngineeringBase::Window& canvas, float deltaTime) {
        menu.update(canvas);

        GameState currentState = menu.getCurrentState();

        if (currentState == GameState::RESTART_GAME) {
            hero.setHP(50);
            currentLevelType = menu.getSelectedLevel();
            if (currentLevelType == LevelType::FINITE_MAP) {
                hero.setPosition(mapW / 2.0f - hero.getWidth() / 2, mapH / 2.0f - hero.getHeight() / 2);
            }
            else {
                hero.setPosition(canvasW / 2.0f, canvasH / 2.0f);
            }
            hero.setScore(0);
            elapsedTime = 0.0f;
            gameOver = false;
            enemiesDefeated = 0;
            score = 0;

            //Initialize each system
            enemySet.init(mapW, mapH);
            itemManager.init(mapW, mapH);
            bulletManager.clear();
            menu.setState(GameState::PLAYING);
        }
        else if (currentState == GameState::PLAYING) {
            currentLevelType = menu.getSelectedLevel();
            updateGameplay(canvas, deltaTime);
        }
        else if (currentState == GameState::SAVE_GAME) {
            saveGameState("quicksave.dat");
        }
        else if (currentState == GameState::LOAD_GAME) {
            loadGameState(canvas, "quicksave.dat");
        }

        if (currentState == GameState::LEVEL_SELECT) {
            if (currentLevelType == LevelType::FINITE_MAP) {
                hero.setPosition(mapW / 2.0f - hero.getWidth() / 2, mapH / 2.0f - hero.getHeight() / 2);
                itemManager.init(mapW, mapH);
            }
            else {
                hero.setPosition(canvasW / 2.0f, canvasH / 2.0f);
                itemManager.init(0, 0);
            }
        }
    }

    void draw(GamesEngineeringBase::Window& canvas) {
        if (menu.getCurrentState() == GameState::PLAYING) {
            if (currentLevelType == LevelType::INFINITE_MAP) {
                map.drawInfinite(canvas, static_cast<float>(camX), static_cast<float>(camY));
            }
            else {
                map.draw(canvas, static_cast<float>(camX), static_cast<float>(camY));
            }
            hero.draw(canvas, static_cast<float>(camX), static_cast<float>(camY));
            enemySet.draw(canvas, camX, camY);
            itemManager.draw(canvas, static_cast<float>(camX), static_cast<float>(camY));
            bulletManager.draw(canvas, camX, camY);

            drawHUD(canvas);
        }

        menu.draw(canvas);
    }

    LevelType getLevelType() const {
        return currentLevelType;
    }

private:
    void updateGameplay(GamesEngineeringBase::Window& canvas, float deltaTime) {
        if (gameOver) {
            menu.setState(GameState::GAME_OVER);
            return;
        }

        if (hero.getHP() <= 0) {
            gameOver = true;
            menu.setState(GameState::GAME_OVER);
            return;
        }

        elapsedTime += deltaTime;
        if (elapsedTime >= totalTime) {
            gameOver = true;
            menu.setState(GameState::GAME_OVER);
            return;
        }

        float dx = 0, dy = 0;
        if (canvas.keyPressed(VK_UP)) dy -= 3;
        if (canvas.keyPressed(VK_DOWN)) dy += 3;
        if (canvas.keyPressed(VK_LEFT)) dx -= 3;
        if (canvas.keyPressed(VK_RIGHT)) dx += 3;
        if (canvas.keyPressed(VK_SPACE)) hero.aoe(enemySet);

        //update location and camera
        if (currentLevelType == LevelType::INFINITE_MAP) {
            hero.updateInfinite(dx, dy, map, deltaTime);

            //camera set
            camX = static_cast<int>(hero.getX() - canvasW / 2.0f);
            camY = static_cast<int>(hero.getY() - canvasH / 2.0f);
        }
        else {
            hero.update(dx, dy, map, enemySet, mapW, mapH, deltaTime);

            camX = static_cast<int>(hero.getX() - canvasW / 2.0f);
            camY = static_cast<int>(hero.getY() - canvasH / 2.0f);

            //For limited maps, prevent crossing boundaries
            if (camX < 0) camX = 0;
            if (camY < 0) camY = 0;
            if (camX > mapW - canvasW) camX = mapW - canvasW;
            if (camY > mapH - canvasH) camY = mapH - canvasH;

            if (mapW < canvasW) camX = (mapW - canvasW) / 2;
            if (mapH < canvasH) camY = (mapH - canvasH) / 2;
        }
        //Update various systems
        enemySet.update(canvas, hero, deltaTime, bulletManager, mapW, mapH, currentLevelType == LevelType::INFINITE_MAP);
        itemManager.update(hero, deltaTime, bulletManager);
        hero.attack(enemySet, bulletManager, deltaTime, itemManager);
        bulletManager.update(deltaTime, hero, enemySet, currentLevelType == LevelType::INFINITE_MAP);

        Collision::bulletCollisions(hero, enemySet, bulletManager);


        updateFPS(deltaTime);
        updateScore();
    }

    void saveGameState(const std::string& filename) {
        SaveData saveData;

        hero.saveState(saveData);
        enemySet.saveState(saveData);
        itemManager.saveState(saveData);

        saveData.elapsedTime = elapsedTime;
        saveData.totalTime = totalTime;
        saveData.gameOver = gameOver;
        saveData.playTime = elapsedTime;
        saveData.gameTime = totalTime - elapsedTime;
        saveData.levelType = currentLevelType;
        saveData.enemiesDefeated = enemiesDefeated;

        if (SaveManager::saveGame(filename, saveData)) {
            std::cout << "Game saved successfully!" << std::endl;
        }

        if (saveData.enemies) delete[] saveData.enemies;
        if (saveData.items) delete[] saveData.items;

        menu.setState(GameState::PLAYING);
    }

    void loadGameState(GamesEngineeringBase::Window& canvas, const std::string& filename) {
        SaveData saveData;
        if (SaveManager::loadGame(filename, saveData)) {
            applySaveData(canvas, saveData);
            std::cout << "Game loaded successfully!" << std::endl;
        }

        if (saveData.enemies) delete[] saveData.enemies;
        if (saveData.items) delete[] saveData.items;
        menu.setState(GameState::PLAYING);
    }

    void applySaveData(GamesEngineeringBase::Window& canvas, const SaveData& data) {
        score = data.score;
        elapsedTime = data.elapsedTime;
        totalTime = data.totalTime;
        gameOver = data.gameOver;
        enemiesDefeated = data.enemiesDefeated;
        currentLevelType = data.levelType;
        menu.setLevel(currentLevelType);

        hero.loadState(data);
        enemySet.loadState(data, canvas, bulletManager, hero, currentLevelType == LevelType::INFINITE_MAP);
        itemManager.loadState(data);

        if (currentLevelType == LevelType::INFINITE_MAP) {
            itemManager.init(0, 0);
        }
        else {
            itemManager.init(mapW, mapH);
        }
    }

    void updateFPS(float deltaTime) {
        frameCount++;
        fpsTimer += deltaTime;
        if (fpsTimer >= 1.0f) {
            fps = frameCount / fpsTimer;
            frameCount = 0;
            fpsTimer = 0.0f;
        }
    }

    void updateScore() {
        score = static_cast<int>(elapsedTime * 10) + enemiesDefeated * 100;
    }

    void drawHUD(GamesEngineeringBase::Window& canvas) {
        static Font font;
        string fpsText = "FPS: " + to_string(static_cast<int>(fps));
        string scoreText = "Score: " + to_string(score);
        string timeText = "Time: " + to_string(static_cast<int>(totalTime - elapsedTime));
        string hpText = "HP: " + to_string(hero.getHP());
        string levelText = "Level: " + string(currentLevelType == LevelType::INFINITE_MAP ? "Infinite" : "Finite");

        font.drawText(canvas, fpsText, 10, 10, 255, 255, 255);
        font.drawText(canvas, scoreText, 10, 30, 255, 255, 255);
        font.drawText(canvas, timeText, 10, 50, 255, 255, 255);
        font.drawText(canvas, hpText, 10, 70, 255, 255, 255);
        font.drawText(canvas, levelText, 10, 90, 255, 255, 255);

        if (itemManager.getBuffActive()) {
            std::string buffText = "Speed BUFF: " + std::to_string(static_cast<int>(itemManager.getBuffTimer())) + "s";
            font.drawText(canvas, buffText, 10, 110, 0, 255, 0);
        }
    }
};

int main() {
    GamesEngineeringBase::Window canvas;
    canvas.create(1024, 768, "Game");

    GamesEngineeringBase::Timer timer;

    Map map;
    map.loadTiles();
    map.loadMap("Resources/tiles.txt");

    Manager manager(canvas, map);

    while (true) {
        canvas.clear();
        canvas.checkInput();

        float deltaTime = timer.dt();
        manager.update(canvas, deltaTime);
        manager.draw(canvas);

        canvas.present();
    }

    return 0;
}