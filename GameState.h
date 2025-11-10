#pragma once

enum class GameState {
    MAIN_MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    LEVEL_SELECT,
    SAVE_GAME,
    LOAD_GAME,
    RESTART_GAME
};

enum class LevelType {
    FINITE_MAP,
    INFINITE_MAP
};

struct EnemySaveData {
    float x, y;
    int hp;
    float speed;
    int type;
    bool valid;
    float attackCooldown;
};

struct ItemSaveData {
    float x, y;
    bool active;
};

struct SaveData {
    int score;
    float playTime;
    LevelType levelType;
    int heroHP;
    float heroX, heroY;
    int enemiesDefeated;
    float gameTime;

    int enemyCount;
    EnemySaveData* enemies;

    int itemCount;
    ItemSaveData* items;

    float elapsedTime;
    float totalTime;
    bool gameOver;

    float enemyElapsedTime;
    float enemyNextGenTime;
    int enemyGenIndex;
    bool enemyGameEnded;

    float itemSpawnTimer;
    float itemNextSpawnTime;
    bool itemBuffActive;
    float itemBuffTimer;

    SaveData() : enemies(nullptr), items(nullptr) {}
};