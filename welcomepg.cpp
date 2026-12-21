#include "welcomepg.h"
#include "game.h"
#include "assets.h"
#include "character.h"
/**
Inside we have our welcome page, play button, choosing character logo, and the option to choose when the player
clicked the character logo. 
 */
WelcomePage::WelcomePage(int width, int height)
    : screenWidth(width),
      screenHeight(height),
      buttonTexture{},
      backgroundTexture{},
      logoTexture{},
      characters{
          Character(0),
          Character(1),
          Character(2),
          Character(3)
      },
      buttonSound{},
      buttonBounds{},
      sourceRec{},
      logoBounds{},
      menuBounds{},
      buttonState(0),
      selectedCharacter(-1),
      characterMenuOpen(false),
      characterJustSelected(false) {}

void WelcomePage::init() {
    InitWindow(screenWidth, screenHeight, "virtual cafe welcome page");
    InitAudioDevice();
    SetTargetFPS(60);

    buttonSound = LoadSound("buttonfx.wav");
    buttonTexture = LoadTexture("image/button.png");
    backgroundTexture = LoadTexture("image/welcomepgcat.png");
    logoTexture = LoadTexture("logos/wbutton1.png");

    for (int i = 0; i < 4; i++) {
        characters[i].Load();
    }

    sourceRec = {0, 0, (float)buttonTexture.width,
                 (float)buttonTexture.height / 3.0f};
    buttonBounds = {
        screenWidth / 2.0f - buttonTexture.width / 2.0f,
        screenHeight / 2.0f - buttonTexture.height / 6.0f,
        (float)buttonTexture.width,
        (float)buttonTexture.height / 3.0f
    };
    logoBounds = {
        (float)screenWidth - 101.0f,
        16.0f,
        75.0f,
        75.0f
    };
    menuBounds = {
        screenWidth / 2.0f - 210.0f,
        screenHeight / 2.0f - 120.0f,
        420.0f,
        240.0f
    };

    for (int i = 0; i < 4; i++) {
        characterCardBounds[i] = {
            menuBounds.x + 20.0f + i * 96.0f,
            menuBounds.y + 55.0f,
            86.0f,
            145.0f
        };
    }
}

void WelcomePage::update() {
    Vector2 mousePoint = GetMousePosition();
    characterJustSelected = false;

    if (CheckCollisionPointRec(mousePoint, logoBounds) &&
        IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        characterMenuOpen = !characterMenuOpen;
    }

    if (characterMenuOpen) {
        for (int i = 0; i < 4; i++) {
            if (CheckCollisionPointRec(mousePoint, characterCardBounds[i]) &&
                IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
                selectedCharacter = i;
                characterMenuOpen = false;
                characterJustSelected = true;
                break;
            }
        }
    }

    if (!characterMenuOpen && !characterJustSelected &&
        CheckCollisionPointRec(mousePoint, buttonBounds)) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) buttonState = 2;
        else buttonState = 1;

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            PlaySound(buttonSound);
            WaitTime(0.50f); //the function given by Copilot Dec 19 - raylib cheatsheet have function WaitTime to delay
            // given sound so that the sound play before switching to the game.

            if (selectedCharacter < 0) {
                Character player;
                selectedCharacter = player.RandomIndex(); 
            }

            unload();

            Game game(1920, 1080, selectedCharacter);
            if (game.OpenCafe()) {
                init();
                selectedCharacter = -1;
                characterMenuOpen = false;
            }
            else {
                return;
            }
        }
    }
    else {
        buttonState = 0;
    }

    sourceRec.y = buttonState * (float)buttonTexture.height / 3.0f;
}

void WelcomePage::draw() {
    Vector2 mousePoint = GetMousePosition();

    BeginDrawing();
    ClearBackground(RAYWHITE);

    Rectangle backgroundSource = {
        0, 0,
        (float)backgroundTexture.width,
        (float)backgroundTexture.height
    };
    Rectangle backgroundDest = {
        0, 0,
        (float)screenWidth,
        (float)screenHeight
    };
    DrawTexturePro(backgroundTexture, backgroundSource, backgroundDest,
                   {0, 0}, 0.0f, WHITE);
    DrawTextureRec(buttonTexture, sourceRec,
                   {buttonBounds.x, buttonBounds.y}, WHITE);
    DrawRectangle(175, 70, 510, 40, DARKEST_BROWN);
    DrawText("Welcome to the Virtual Cafe", 182, 72, 35, BEIGE);
    DrawTexturePro(logoTexture,
                   {0, 0, (float)logoTexture.width, (float)logoTexture.height},
                   logoBounds, {0, 0}, 0.0f, WHITE);

    if (CheckCollisionPointRec(mousePoint, logoBounds)) {
        Rectangle tooltip = {
            logoBounds.x - 150.0f,
            logoBounds.y + logoBounds.height + 8.0f,
            225.0f,
            34.0f
        };
        DrawRectangleRounded(tooltip, 0.15f, 8, DARKEST_BROWN);
        DrawText("Choose Character", (int)tooltip.x + 12,
                 (int)tooltip.y + 8, 18, BEIGE);
    }

    if (selectedCharacter >= 0) {
        DrawText(TextFormat("Character: %s", //%s - space
                            characters[selectedCharacter].GetName()),
                 20, 20, 20, DARKEST_BROWN);
    }

    if (characterMenuOpen) {
        DrawRectangle(0, 0, screenWidth, screenHeight, LIGHT_BLACK);
        DrawRectangleRounded(menuBounds, 0.08f, 10, DARK_CREAM);
        DrawRectangleRoundedLines(menuBounds, 0.08f, 10, DARKEST_BROWN);
        DrawText("Choose your character",
                 (int)menuBounds.x + 20, (int)menuBounds.y + 18,
                 24, DARKEST_BROWN);

        for (int i = 0; i < 4; i++) {
            bool hovered =
                CheckCollisionPointRec(mousePoint, characterCardBounds[i]);
            DrawRectangleRounded(characterCardBounds[i], 0.12f, 8,
                                 hovered ? TAN : DARK_CREAM);
            DrawRectangleRoundedLines(characterCardBounds[i], 0.12f, 8,
                                      DARKEST_BROWN);

            Texture2D frontTexture =
                characters[i].GetTexture(CharacterDirection::FRONT);
            Rectangle characterSource = {
                0,
                0,
                (float)characters[i].GetFrameWidth(),
                (float)characters[i].GetFrameHeight()
            };
            Rectangle characterDest = {
                characterCardBounds[i].x + 13.0f,
                characterCardBounds[i].y + 8.0f,
                60.0f,
                102.0f
            };
            DrawTexturePro(frontTexture, characterSource, characterDest,
                           {0, 0}, 0.0f, WHITE);

            int nameWidth = MeasureText(characters[i].GetName(), 18);
            DrawText(characters[i].GetName(),
                     (int)(characterCardBounds[i].x +
                           characterCardBounds[i].width / 2.0f -
                           nameWidth / 2.0f),
                     (int)(characterCardBounds[i].y + 116.0f),
                     18, DARKEST_BROWN);
        }
    }

    EndDrawing();
}

void WelcomePage::unload() {
    if (buttonSound.frameCount != 0) UnloadSound(buttonSound);
    if (buttonTexture.id != 0) UnloadTexture(buttonTexture);
    if (backgroundTexture.id != 0) UnloadTexture(backgroundTexture);
    if (logoTexture.id != 0) UnloadTexture(logoTexture);
    for (int i = 0; i < 4; i++) {
        characters[i].Unload();
    }
    CloseAudioDevice();
    CloseWindow();
}

void WelcomePage::run() {
    init();

    while (!WindowShouldClose()) {
        update();
        draw();

        if (!IsWindowReady()) {
            break;
        }
    }

    unload();
}
