#pragma once
#include "GamesEngineeringBase.h"
#include "GameState.h"
#include "SaveManager.h"

class Font;

class Menu {
public:
    Menu();
    ~Menu();

    void update(GamesEngineeringBase::Window& canvas);
    void draw(GamesEngineeringBase::Window& canvas);

    //Current game status
    GameState getCurrentState() const { 
        return currentState;
    }
    void setState(GameState state) { 
        currentState = state;
    }

    //Get/set the currently selected map type
    LevelType getSelectedLevel() const { 
        return selectedLevel; 
    }
    void setLevel(LevelType level) { 
        selectedLevel = level;
    }

    bool getSaveFiles(char** files, int* count);
    void refreshSaveFiles();
    bool loadGame(const std::string& filename, SaveData& data);
    bool saveGame(const std::string& filename, const SaveData& data);

private:
    bool upPressedLast;
    bool downPressedLast;
    bool enterPressedLast;
    bool escapePressedLast;

    GameState currentState;
    LevelType selectedLevel;
    int mainMenuSelection;
    int pauseMenuSelection;
    int gameOverMenuSelection;
    int levelSelectSelection;
    int saveFileSelection;

    char** saveFiles;
    int saveFileCount;

    void drawMainMenu(GamesEngineeringBase::Window& canvas, Font& font);
    void drawPauseMenu(GamesEngineeringBase::Window& canvas, Font& font);
    void drawGameOverMenu(GamesEngineeringBase::Window& canvas, Font& font);
    void drawLevelSelectMenu(GamesEngineeringBase::Window& canvas, Font& font);

    void cleanupSaveFiles();
};