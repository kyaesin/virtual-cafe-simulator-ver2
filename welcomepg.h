#ifndef WELCOME_PAGE_H
#define WELCOME_PAGE_H

#include "raylib.h"
#include "character.h"

class WelcomePage {
public:
    WelcomePage(int width, int height);
    void run();

private:
    int screenWidth;
    int screenHeight;

    Texture2D buttonTexture;
    Texture2D backgroundTexture;
    Texture2D logoTexture;
    Character characters[4];
    Sound buttonSound;

    Rectangle buttonBounds;
    Rectangle sourceRec;
    Rectangle logoBounds;
    Rectangle menuBounds;
    Rectangle characterCardBounds[4];

    int buttonState;
    int selectedCharacter;
    bool characterMenuOpen;
    bool characterJustSelected;

    void init();
    void update();
    void draw();
    void unload();
};

#endif
