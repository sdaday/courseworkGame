#pragma once
#include "GamesEngineeringBase.h"
#include <string>

class Font {
private:
    int charWidth, charHeight;
    float scale;

public:
    Font();
    void drawText(GamesEngineeringBase::Window& canvas, const std::string& text, int x, int y, unsigned char r, unsigned char g, unsigned char b, float scale = 2);

    int getTextWidth(const std::string& text, float scale = 2) const;
    int charToIndex(char c) const {
        return (c >= 32 && c <= 126) ? (c - 32) : 0;
    }
};