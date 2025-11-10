#include "Menu.h"
#include "Font.h"
#include <fstream>
#include <sstream>
#include <iostream>

Menu::Menu()
    : currentState(GameState::MAIN_MENU)
    , selectedLevel(LevelType::FINITE_MAP)
    , mainMenuSelection(0)
    , pauseMenuSelection(0)
    , gameOverMenuSelection(0)
    , levelSelectSelection(0)
    , saveFileSelection(0)
    , upPressedLast(false)
    , downPressedLast(false)
    , enterPressedLast(false)
    , escapePressedLast(false)
    , saveFiles(nullptr)
    , saveFileCount(0) {
    refreshSaveFiles();
}

Menu::~Menu() {
    cleanupSaveFiles();
}

void Menu::cleanupSaveFiles() {
    if (saveFiles) {
        for (int i = 0; i < saveFileCount; i++) {
            delete[] saveFiles[i];
        }
        delete[] saveFiles;
        saveFiles = nullptr;
        saveFileCount = 0;
    }
}

void Menu::update(GamesEngineeringBase::Window& canvas) {
    bool upPressed = canvas.keyPressed(VK_UP);
    bool downPressed = canvas.keyPressed(VK_DOWN);
    bool enterPressed = canvas.keyPressed(VK_RETURN);
    bool escapePressed = canvas.keyPressed(VK_ESCAPE);
    bool upJustPressed = upPressed && !upPressedLast;
    bool downJustPressed = downPressed && !downPressedLast;
    bool enterJustPressed = enterPressed && !enterPressedLast;
    bool escapeJustPressed = escapePressed && !escapePressedLast;

    switch (currentState) {
    case GameState::MAIN_MENU:
        if (upJustPressed) mainMenuSelection = (mainMenuSelection - 1 + 3) % 3;
        if (downJustPressed) mainMenuSelection = (mainMenuSelection + 1) % 3;
        if (enterJustPressed) {
            switch (mainMenuSelection) {
            case 0: currentState = GameState::LEVEL_SELECT; break;
            case 1: currentState = GameState::LOAD_GAME; break;
            case 2: exit(0); break;
            }
        }
        break;

    case GameState::PAUSED:
        if (upJustPressed) pauseMenuSelection = (pauseMenuSelection - 1 + 4) % 4;
        if (downJustPressed) pauseMenuSelection = (pauseMenuSelection + 1) % 4;
        if (enterJustPressed) {
            switch (pauseMenuSelection) {
            case 0: currentState = GameState::PLAYING; break;
            case 1: currentState = GameState::SAVE_GAME; break;
            case 2: currentState = GameState::LOAD_GAME; break;
            case 3: currentState = GameState::MAIN_MENU; break;
            }
        }
        break;

    case GameState::GAME_OVER:
        if (upJustPressed) gameOverMenuSelection = (gameOverMenuSelection - 1 + 3) % 3;
        if (downJustPressed) gameOverMenuSelection = (gameOverMenuSelection + 1) % 3;
        if (enterJustPressed) {
            switch (gameOverMenuSelection) {
            case 0: currentState = GameState::RESTART_GAME; break;
            case 1: currentState = GameState::MAIN_MENU; break;
            case 2: exit(0); break;
            }
        }
        break;

    case GameState::LEVEL_SELECT:
        if (upJustPressed) levelSelectSelection = (levelSelectSelection - 1 + 2) % 2;
        if (downJustPressed) levelSelectSelection = (levelSelectSelection + 1) % 2;
        if (enterJustPressed) {
            selectedLevel = (levelSelectSelection == 0) ? LevelType::FINITE_MAP : LevelType::INFINITE_MAP;
            currentState = GameState::RESTART_GAME;
        }
        break;
    }

    //esc
    if (escapeJustPressed) {
        if (currentState == GameState::PLAYING) {
            currentState = GameState::PAUSED;
            pauseMenuSelection = 0;
        }
        else if (currentState == GameState::PAUSED) {
            currentState = GameState::PLAYING;
        }
        else if (currentState == GameState::LEVEL_SELECT || currentState == GameState::MAIN_MENU) {
            currentState = GameState::MAIN_MENU;
        }
    }

    upPressedLast = upPressed;
    downPressedLast = downPressed;
    enterPressedLast = enterPressed;
    escapePressedLast = escapePressed;
}

void Menu::draw(GamesEngineeringBase::Window& canvas) {
    static Font font;

    switch (currentState) {
    case GameState::MAIN_MENU: drawMainMenu(canvas, font); break;
    case GameState::PAUSED: drawPauseMenu(canvas, font); break;
    case GameState::GAME_OVER: drawGameOverMenu(canvas, font); break;
    case GameState::LEVEL_SELECT: drawLevelSelectMenu(canvas, font); break;
    default: break;
    }
}

void Menu::drawMainMenu(GamesEngineeringBase::Window& canvas, Font& font) {
    int centerX = canvas.getWidth() / 2;
    int centerY = canvas.getHeight() / 2;

    std::string title = "COURSEWORK GAME";
    std::string menuItems[] = { "New Game", "Load Game", "Exit" };

    int titleWidth = font.getTextWidth(title);
    font.drawText(canvas, title, centerX - titleWidth / 2, centerY - 100, 255, 255, 0);

    for (int i = 0; i < 3; i++) {
        int y = centerY - 50 + i * 30;
        int textWidth = font.getTextWidth(menuItems[i]);
        int x = centerX - textWidth / 2;

        if (i == mainMenuSelection) {
            std::string selectedText = "> " + menuItems[i] + " <";
            int selectedWidth = font.getTextWidth(selectedText);
            font.drawText(canvas, selectedText, centerX - selectedWidth / 2, y, 255, 255, 0);
        }
        else {
            font.drawText(canvas, menuItems[i], x, y, 255, 255, 255);
        }
    }
}

void Menu::drawPauseMenu(GamesEngineeringBase::Window& canvas, Font& font) {
    int centerX = canvas.getWidth() / 2;
    int centerY = canvas.getHeight() / 2;

    std::string title = "PAUSED";
    std::string menuItems[] = { "Resume", "Save Game", "Load Game", "Main Menu" };

    int titleWidth = font.getTextWidth(title);
    font.drawText(canvas, title, centerX - titleWidth / 2, centerY - 100, 255, 255, 0);

    for (int i = 0; i < 4; i++) {
        int y = centerY - 50 + i * 30;
        int textWidth = font.getTextWidth(menuItems[i]);
        int x = centerX - textWidth / 2;

        if (i == pauseMenuSelection) {
            std::string selectedText = "> " + menuItems[i] + " <";
            int selectedWidth = font.getTextWidth(selectedText);
            font.drawText(canvas, selectedText, centerX - selectedWidth / 2, y, 255, 255, 0);
        }
        else {
            font.drawText(canvas, menuItems[i], x, y, 255, 255, 255);
        }
    }
}

void Menu::drawGameOverMenu(GamesEngineeringBase::Window& canvas, Font& font) {
    int centerX = canvas.getWidth() / 2;
    int centerY = canvas.getHeight() / 2;

    std::string title = "GAME OVER";
    std::string menuItems[] = { "Restart", "Main Menu", "Exit" };

    int titleWidth = font.getTextWidth(title);
    font.drawText(canvas, title, centerX - titleWidth / 2, centerY - 100, 255, 0, 0);

    for (int i = 0; i < 3; i++) {
        int y = centerY - 50 + i * 30;
        int textWidth = font.getTextWidth(menuItems[i]);
        int x = centerX - textWidth / 2;

        if (i == gameOverMenuSelection) {
            std::string selectedText = "> " + menuItems[i] + " <";
            int selectedWidth = font.getTextWidth(selectedText);
            font.drawText(canvas, selectedText, centerX - selectedWidth / 2, y, 255, 255, 0);
        }
        else {
            font.drawText(canvas, menuItems[i], x, y, 255, 255, 255);
        }
    }
}

void Menu::drawLevelSelectMenu(GamesEngineeringBase::Window& canvas, Font& font) {
    int centerX = canvas.getWidth() / 2;
    int centerY = canvas.getHeight() / 2;

    std::string title = "SELECT LEVEL";
    std::string menuItems[] = { "Finite Map", "Infinite Map" };

    int titleWidth = font.getTextWidth(title);
    font.drawText(canvas, title, centerX - titleWidth / 2, centerY - 100, 255, 255, 0);

    for (int i = 0; i < 2; i++) {
        int y = centerY - 50 + i * 30;
        int textWidth = font.getTextWidth(menuItems[i]);
        int x = centerX - textWidth / 2;

        if (i == levelSelectSelection) {
            std::string selectedText = "> " + menuItems[i] + " <";
            int selectedWidth = font.getTextWidth(selectedText);
            font.drawText(canvas, selectedText, centerX - selectedWidth / 2, y, 255, 255, 0);
        }
        else {
            font.drawText(canvas, menuItems[i], x, y, 255, 255, 255);
        }
    }
}

bool Menu::getSaveFiles(char** files, int* count) {
    cleanupSaveFiles();

    saveFiles = new char* [100];
    for (int i = 0; i < 100; i++) {
        saveFiles[i] = nullptr;
    }
    saveFileCount = 0;

    bool result = SaveManager::getSaveFiles(saveFiles, &saveFileCount);

    if (files && saveFileCount > 0) {
        for (int i = 0; i < saveFileCount && i < 100; i++) {
            if (saveFiles[i]) {
                int len = (int)strlen(saveFiles[i]);
                files[i] = new char[len + 1];
                snprintf(files[i], sizeof(saveFiles[i]), "%s", saveFiles[i]);
            }
        }
    }
    if (count) *count = saveFileCount;

    return result;
}

void Menu::refreshSaveFiles() {
    cleanupSaveFiles();
    saveFiles = new char* [100];
    for (int i = 0; i < 100; i++) {
        saveFiles[i] = nullptr;
    }
    SaveManager::getSaveFiles(saveFiles, &saveFileCount);
}

bool Menu::loadGame(const std::string& filename, SaveData& data) {
    return SaveManager::loadGame(filename, data);
}

bool Menu::saveGame(const std::string& filename, const SaveData& data) {
    return SaveManager::saveGame(filename, data);
}