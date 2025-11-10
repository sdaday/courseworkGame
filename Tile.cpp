#include "Tiles.h"

void Tiles::load(const string& filename) { sprite.load(filename); }

void Tiles::draw(GamesEngineeringBase::Window& canvas, int x, int y) {
    if (sprite.width == 0 || sprite.height == 0) return;
    for (unsigned int m = 0; m < sprite.height; m++)
        if (y + m >= 0 && y + m < canvas.getHeight())
            for (unsigned int n = 0; n < sprite.width; n++)
                if (x + n >= 0 && x + n < canvas.getWidth())
                    canvas.draw(x + n, y + m, sprite.atUnchecked(n, m));
}

Map::Map() {}

Map::~Map() {
    if (mapData != nullptr) {
        for (int i = 0; i < height; ++i)
            delete[] mapData[i];
        delete[] mapData;
    }
}

void Map::loadTiles(const string& s) {
    for (int i = 0; i < tileNum; ++i)
        tiles[i].load("Resources/" + s + std::to_string(i) + ".png");
}

void Map::loadMap(const string& filename) {
    ifstream file(filename);
    string line;
    //First read, count the number of rows and columns
    while (getline(file, line)) {
        height++;
        stringstream ss(line);
        string token;
        int count = 0;
        //Separate by comma and count the number of columns
        while (getline(ss, token, ',')) count++;
        width = max(width, count);
    }
    file.close();

    mapData = new int* [height];
    for (int i = 0; i < height; ++i)
        mapData[i] = new int[width]();

    //Second reading, filling in map data
    ifstream file2(filename);
    int rowIndex = 0;
    while (getline(file2, line)) {
        stringstream ss(line);
        string token;
        int columnIndex = 0;
        while (getline(ss, token, ',') && columnIndex < width) {
            //tiles index
            mapData[rowIndex][columnIndex] = std::stoi(token);
            columnIndex++;
        }
        rowIndex++;
    }
    file2.close();
}

void Map::draw(GamesEngineeringBase::Window& canvas, float camX, float camY) {
    int canvasW = canvas.getWidth();
    int canvasH = canvas.getHeight();

    //Draw the map within the camera's range
    int startX = max(0, static_cast<int>(camX / tileSize));
    int startY = max(0, static_cast<int>(camY / tileSize));
    //Draw 2 columns/rows to eliminate the gaps at the critical position of the camera.
    int endX = min(width, startX + (canvasW / tileSize) + 2);
    int endY = min(height, startY + (canvasH / tileSize) + 2);
    for (int y = startY; y < endY; ++y)
        for (int x = startX; x < endX; ++x) {
            int id = mapData[y][x];
            if (id >= 0 && id < tileNum)
                tiles[id].draw(canvas, x * tileSize - static_cast<int>(camX), y * tileSize - static_cast<int>(camY));
        }
}

void Map::drawInfinite(GamesEngineeringBase::Window& canvas, float camX, float camY) {
    int canvasW = canvas.getWidth();
    int canvasH = canvas.getHeight();

    int startTileX = static_cast<int>(camX / tileSize) - 1;
    int startTileY = static_cast<int>(camY / tileSize) - 1;
    int endTileX = startTileX + (canvasW / tileSize) + 2;
    int endTileY = startTileY + (canvasH / tileSize) + 2;

    for (int y = startTileY; y < endTileY; ++y)
        for (int x = startTileX; x < endTileX; ++x) {
            //use modular operators to package block indexes
            int tileX = x % width;
            if (tileX < 0) tileX += width;
            int tileY = y % height;
            if (tileY < 0) tileY += height;

            //The tile ID is retrieved from the map array and drawn relative to the camera’s offset
            int id = mapData[tileY][tileX];
            if (id >= 0 && id < tileNum)
                tiles[id].draw(canvas, x * tileSize - static_cast<int>(camX), y * tileSize - static_cast<int>(camY));
        }
}

bool Map::isBlocked(float x, float y) {
    //Convert world coordinates to map tile index
    int tileX = static_cast<int>(x / tileSize);
    int tileY = static_cast<int>(y / tileSize);

    if (tileX < 0 || tileY < 0 || tileX >= width || tileY >= height) return true;
    int tileID = mapData[tileY][tileX];

    //Determine tile index
    return (tileID >= 14 && tileID <= 22);
}

bool Map::isBlockedInfinite(float x, float y) {
    //Calculate cycle coordinates:
    float relativeX = static_cast<float>(fmod(x, width * tileSize));
    float relativeY = static_cast<float>(fmod(y, height * tileSize));

    //Negative correction:
    if (relativeX < 0) relativeX += width * tileSize;
    if (relativeY < 0) relativeY += height * tileSize;

    //Convert to tile index
    int tileX = static_cast<int>(relativeX / tileSize);
    int tileY = static_cast<int>(relativeY / tileSize);

    int tileID = mapData[tileY][tileX];

    //Determine tile index
    return (tileID >= 14 && tileID <= 22);
}