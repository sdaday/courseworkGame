#include "SaveManager.h"

bool SaveManager::getSaveFiles(char** files, int* count) {
    *count = 0;
    std::string saveDir = getSaveDirectory();

#ifdef _WIN32
    std::string searchPath = saveDir + "/*.dat";
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);

    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                if (*count < 100) {
                    int len = (int)strlen(findData.cFileName);
                    files[*count] = new char[len + 1];
                    snprintf(files[*count], sizeof(findData.cFileName), "%s", findData.cFileName);
                    (*count)++;
                }
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }
#else
    DIR* dir = opendir(saveDir.c_str());
    if (dir) {
        struct dirent* entry;
        while ((entry = readdir(dir)) != nullptr) {
            std::string filename = entry->d_name;
            if (filename.length() > 4 && filename.substr(filename.length() - 4) == ".dat") {
                if (*count < 100) {
                    int len = filename.length();
                    files[*count] = new char[len + 1];
                    strcpy(files[*count], filename.c_str());
                    (*count)++;
                }
            }
        }
        closedir(dir);
    }
#endif

    return true;
}

bool SaveManager::saveGame(const std::string& filename, const SaveData& data) {
    //Ensure that the archive directory exists
    createSaveDirectory();
    std::string fullPath = getFullPath(filename);

    std::ofstream file(fullPath, std::ios::binary);
    if (!file) {
        std::cout << "Failed to create save file: " << fullPath << std::endl;
        return false;
    }

    //write data core data
    file.write((char*)&data.score, sizeof(int));
    file.write((char*)&data.playTime, sizeof(float));
    file.write((char*)&data.levelType, sizeof(LevelType));
    file.write((char*)&data.heroHP, sizeof(int));
    file.write((char*)&data.heroX, sizeof(float));
    file.write((char*)&data.heroY, sizeof(float));
    file.write((char*)&data.enemiesDefeated, sizeof(int));
    file.write((char*)&data.gameTime, sizeof(float));

    //enemy data
    file.write((char*)&data.enemyCount, sizeof(int));
    if (data.enemyCount > 0 && data.enemies != nullptr) {
        file.write((char*)data.enemies, data.enemyCount * sizeof(EnemySaveData));
    }

    //item data
    file.write((char*)&data.itemCount, sizeof(int));
    if (data.itemCount > 0 && data.items != nullptr) {
        file.write((char*)data.items, data.itemCount * sizeof(ItemSaveData));
    }

    file.write((char*)&data.elapsedTime, sizeof(float));
    file.write((char*)&data.totalTime, sizeof(float));
    file.write((char*)&data.gameOver, sizeof(bool));
    file.write((char*)&data.enemyElapsedTime, sizeof(float));
    file.write((char*)&data.enemyNextGenTime, sizeof(float));
    file.write((char*)&data.enemyGenIndex, sizeof(int));
    file.write((char*)&data.enemyGameEnded, sizeof(bool));

    file.write((char*)&data.itemSpawnTimer, sizeof(float));
    file.write((char*)&data.itemNextSpawnTime, sizeof(float));
    file.write((char*)&data.itemBuffActive, sizeof(bool));
    file.write((char*)&data.itemBuffTimer, sizeof(float));

    file.close();

    if (!file.good()) {
        std::cout << "Error writing to save file: " << fullPath << std::endl;
        return false;
    }

    std::cout << "Game saved: " << fullPath << std::endl;
    return true;
}

bool SaveManager::loadGame(const std::string& filename, SaveData& data) {
    std::string fullPath = getFullPath(filename);

    if (!fileExists(fullPath)) {
        std::cout << "Save file not found: " << fullPath << std::endl;
        return false;
    }

    std::ifstream file(fullPath, std::ios::binary);
    if (!file) {
        std::cout << "Failed to open save file: " << fullPath << std::endl;
        return false;
    }

    file.read((char *)&data.score, sizeof(int));
    file.read((char*)&data.playTime, sizeof(float));
    file.read((char*)&data.levelType, sizeof(LevelType));
    file.read((char*)&data.heroHP, sizeof(int));
    file.read((char*)&data.heroX, sizeof(float));
    file.read((char*)&data.heroY, sizeof(float));
    file.read((char*)&data.enemiesDefeated, sizeof(int));
    file.read((char*)&data.gameTime, sizeof(float));

    file.read((char*)&data.enemyCount, sizeof(int));
    if (data.enemyCount > 0) {
        data.enemies = new EnemySaveData[data.enemyCount];
        file.read((char*)data.enemies, data.enemyCount * sizeof(EnemySaveData));
    }

    file.read((char*)&data.itemCount, sizeof(int));
    if (data.itemCount > 0) {
        data.items = new ItemSaveData[data.itemCount];
        file.read((char*)data.items, data.itemCount * sizeof(ItemSaveData));
    }

    file.read((char*)&data.elapsedTime, sizeof(float));
    file.read((char*)&data.totalTime, sizeof(float));
    file.read((char*)&data.gameOver, sizeof(bool));

    file.read((char*)&data.enemyElapsedTime, sizeof(float));
    file.read((char*)&data.enemyNextGenTime, sizeof(float));
    file.read((char*)&data.enemyGenIndex, sizeof(int));
    file.read((char*)&data.enemyGameEnded, sizeof(bool));

    file.read((char*)&data.itemSpawnTimer, sizeof(float));
    file.read((char*)&data.itemNextSpawnTime, sizeof(float));
    file.read((char*)&data.itemBuffActive, sizeof(bool));
    file.read((char*)&data.itemBuffTimer, sizeof(float));

    file.close();

    if (!file.good() && !file.eof()) {
        std::cout << "Error reading save file: " << fullPath << std::endl;
        return false;
    }

    std::cout << "Game loaded: " << fullPath << std::endl;
    return true;
}

bool SaveManager::fileExists(const std::string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

bool SaveManager::createSaveDirectory() {
    std::string saveDir = getSaveDirectory();

    if (fileExists(saveDir)) {
        return true;
    }

    int result = CREATE_DIR(saveDir.c_str());
    if (result == 0) {
        std::cout << "Created save directory: " << saveDir << std::endl;
        return true;
    }
    else {
        std::cout << "Failed to create save directory: " << saveDir << std::endl;
        return false;
    }
}

std::string SaveManager::getSaveDirectory() {
#ifdef _WIN32
    return "saves";
#else
    return "./saves";
#endif
}

std::string SaveManager::getFullPath(const std::string& filename) {
    return getSaveDirectory() + "/" + filename;
}