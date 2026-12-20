#ifndef GAME_H
#define GAME_H

#include "menu.h"
#include "assets.h"
#include "furniture.h"

class Game {
public:
    Game(int width, int height, int characterIndex = -1);
    bool OpenCafe();
    void MenuFileLoad();
    void Music();
private:
    int screenWidth;
    int screenHeight;
    int selectedCharacter;
    Counter c1;
    Menu m;
    Texture2D cafeBackground;
    bool IsMusicOn;
};

#endif