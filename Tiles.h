#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include "GamesEngineeringBase.h"
using namespace std;

class Tiles {
    GamesEngineeringBase::Image sprite;
public:
    Tiles() {}
    void load(const string& filename);
    void draw(GamesEngineeringBase::Window& canvas, int x, int y);
};

class Map {
    static const int tileNum = 24;
    static const int tileSize = 32;
    Tiles tiles[tileNum];
    int** mapData = nullptr;
    int width = 0, height = 0;
public:
    Map();
    ~Map();
    void loadTiles(const string& s = "");
    void loadMap(const string& filename);
    void draw(GamesEngineeringBase::Window& canvas, float camX, float camY);
    void drawInfinite(GamesEngineeringBase::Window& canvas, float camX, float camY);
    bool isBlocked(float x, float y);
    bool isBlockedInfinite(float x, float y);

    int getMapWidth() { return width; }
    int getMapHeight() { return height; }
    int getTileSize() { return tileSize; }
};