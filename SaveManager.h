#pragma once

#include <string>
#include <fstream>
#include <iostream>
#include <sys/stat.h>
#include "GameState.h"

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define CREATE_DIR(dir) _mkdir(dir)
#else
#include <dirent.h>
#include <unistd.h>
#define CREATE_DIR(dir) mkdir(dir, 0755)
#endif

class SaveManager {
public:
    static bool getSaveFiles(char** files, int* count);
    static bool saveGame(const std::string& filename, const SaveData& data);
    static bool loadGame(const std::string& filename, SaveData& data);
    static bool fileExists(const std::string& filename);
    static bool createSaveDirectory();

private:
    static std::string getSaveDirectory();
    static std::string getFullPath(const std::string& filename);
};