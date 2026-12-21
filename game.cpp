#include <iostream>
#include "raylib.h"
#include "welcomepg.h"
#include "game.h"
#include "character.h"
#include "coffee.h"
using namespace std;
/**
    Using 
*/

Game::Game(int width, int height, int characterIndex)
    : screenWidth(width), screenHeight(height), selectedCharacter(characterIndex), cafeBackground{}, IsMusicOn(true) {}

void Game::MenuFileLoad(){
    m.LoadMenu();
}

void Game::Music(){
    /*
    Asked chatgpt: how to use button 1 and 0 to turn on and off the songs from current position
    generated text:
        if (IsKeyPressed(KEY_ONE))
    {
        ResumeMusicStream(cafeMusic.at(0));
        IsMusicOn = true;
    }
        I could understand the rest of them after given answer

    */
    if (IsMusicOn && !IsMusicStreamPlaying(cafeMusic.at(0)))
    {
        PlayMusicStream(cafeMusic.at(0));
    }

    if (IsKeyPressed(KEY_N))
    {
        ResumeMusicStream(cafeMusic.at(0));
        IsMusicOn = true;
    }
    else if (IsKeyPressed(KEY_M))
    {
        PauseMusicStream(cafeMusic.at(0));
        IsMusicOn = false;
    }
    if (IsMusicOn)
    {
        UpdateMusicStream(cafeMusic.at(0));
    }

}

bool Game::OpenCafe() {
    // Allow the window to be resized
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // int screenWidth = 1920; //Ignore this line, we want to use the classmember variable instead
    // int screenHeight = 1080;

    /* raylib graphics + games library: open a window, size 1920x1080 pixels */
    InitWindow(screenWidth, screenHeight, "cafe");
    InitAudioDevice();
    LoadFontAsset();
    LoadMusicAssets();
    MenuFileLoad();

    // Cap the maximum window size (in pixels)
    int maxWidth = 1920;
    int maxHeight = 1080;
    SetWindowMaxSize(maxWidth, maxHeight); //Set window maximum dimensions (for FLAG_WINDOW_RESIZABLE)
    MaximizeWindow(); //turn on lateer
    SetTargetFPS(60);  // FPS = frame rate, 60 per second, caps the window rendering

    // load a TEXTURE, an image that will fill a shape
    /* more info: https://www.raylib.com/examples/textures/loader.html?name=textures_image_drawing */
    Texture2D photo = LoadTexture("image/cafebg.png");
    Texture2D barista = LoadTexture("image/barista.png");
    Texture2D barrier = LoadTexture("image/cafebg-barriers.png");
    Texture2D backButton = LoadTexture("logos/wbutton4.png");
    Image barrierMask = LoadImage("image/cafebg-obstacle.png");

    if (selectedCharacter < 0 || selectedCharacter > 3)
    {
        selectedCharacter = Character::RandomIndex();
    }

    Character player(selectedCharacter);
    player.Load();

    if (photo.id == 0 || barista.id == 0 || barrier.id == 0 || backButton.id == 0 ||
        !player.IsLoaded() || barrierMask.data == nullptr) {
        TraceLog(LOG_ERROR, "Could not load one or more cafe textures");
        if (photo.id != 0) UnloadTexture(photo);
        if (barista.id != 0) UnloadTexture(barista);
        player.Unload();
        if (barrier.id != 0) UnloadTexture(barrier);
        if (backButton.id != 0) UnloadTexture(backButton);
        if (barrierMask.data != nullptr) UnloadImage(barrierMask);
        UnloadFontAsset();
        UnloadMusicAssets();
        CloseAudioDevice();
        CloseWindow();
        return false;
    }

    player.Init(Rectangle{
        .x = GetScreenWidth() * 0.6f,
        .y = GetScreenHeight() * 0.7f,
        .width = 250.0f,
        .height = 250.0f
    });

    Rectangle backButtonBounds = {
        (float)GetScreenWidth() - 110.0f,
        (float)GetScreenHeight() - 110.0f,
        100.0f,
        100.0f
    };
    bool returnToWelcome = false;
    Vector2 mousePoint = { 0.0f, 0.0f };
    mousePoint = GetMousePosition();
    /* opens the graphics library window! */
    while (!WindowShouldClose()) {
        if (!IsWindowMaximized()) {
            screenWidth = 1024;
            screenHeight = 720;
            SetWindowSize(screenWidth, screenHeight);
        }
        else if (IsWindowMaximized()) {
            screenWidth = GetScreenWidth();
            screenHeight = GetScreenHeight();
        }

        player.Update(
            (float)GetScreenHeight() - 40.0f,
            barrierMask,
            GetScreenWidth(),
            GetScreenHeight()
        );
        Music();

        backButtonBounds.x = (float)GetScreenWidth() - 110.0f;
        if (CheckCollisionPointRec(mousePoint, backButtonBounds) &&
            IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            returnToWelcome = true;
            break;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        //from Hackathon#2 example.cpp
        // we need to draw a SHAPE to fill with the TEXTURE (image)
        // parameters: texture, shape, destination, origin, rotation, color tint
        Rectangle source = { 0, 0, (float)photo.width, (float)photo.height };
        Rectangle dest   = { 0, 0, (float)screenWidth, (float)screenHeight };
        Rectangle source2 = { 0, 0, (float)barista.width, (float)barista.height };
        float baristaHeight = screenHeight * 0.35f; // barista height is 35% of the screen height
        float baristaWidth = baristaHeight * ((float)barista.width / (float)barista.height); // barista width is proportional to the barista height
        Rectangle dest2 = {
            (screenWidth * 0.5f) + (baristaWidth * 0.15f), // barista is slightly to the right of center
            screenHeight - 840.0f, // barista is 840 pixels from the bottom of the screen
            baristaWidth* 0.45f, // barista width is 45% of the calculated barista width
            baristaHeight* 0.45f // barista height is 45% of the calculated barista height
        };


        DrawTexturePro(photo, source, dest, {0, 0}, 0.0f, WHITE);
        DrawTexturePro(barista, source2, dest2, {0, 0}, 0.0f, WHITE);
        // parameters: texture, shape, destination, origin, rotation, color tint

        // DrawTexturePro(
        //     player.GetCurrentTexture(),
        //     player.GetSourceFrame(),
        //     player.GetBounds(),
        //     {0, 0},
        //     0.0f,
        //     WHITE
        // );

        // DrawText(message.c_str(), 40, 40, 24, textColor);
        // // message, x, y, font-size, color
        // // more colors you can use with raylib:
        // // https://www.raylib.com/examples/shapes/loader.html?name=shapes_colors_palette

        //DrawTexturePro(barrier, source, dest, {0, 0}, 0.0f, WHITE);
        DrawTexturePro(
            backButton,
            {0, 0, (float)backButton.width, (float)backButton.height},
            backButtonBounds,
            {0, 0},
            0.0f,
            WHITE
        );
        DrawTexturePro(
            player.GetCurrentTexture(),
            player.GetSourceFrame(),
            player.GetBounds(),
            {0, 0},
            0.0f,
            WHITE
        );
        
        DrawTexturePro(barrier, source, dest, {0, 0}, 0.0f, WHITE);

        //c1.RecDraw(); -> first testing
        DrawTextEx(cafeFont,"Press N - Music ON", {1690, 370}, 30, 1,CREAM);
        DrawTextEx(cafeFont,"Press M - Music OFF",{1690, 400}, 30, 1, CREAM);
        m.MenuBoard();


        if(c1.CheckCollision(player)){
          m.startConversation();
        }
        if(IsKeyPressed(KEY_Z)){
            Coffee coffee;
            coffee.run();
            break;
        }
        EndDrawing();
    }

    UnloadTexture(photo);
    UnloadTexture(barista);
    player.Unload();
    UnloadTexture(barrier);
    UnloadTexture(backButton);
    UnloadImage(barrierMask);
    UnloadFontAsset();
    UnloadMusicAssets();
    CloseAudioDevice();
    CloseWindow();
    cout << endl << endl << endl;
    cout << "more can happen in the terminal after the window is closed ..." << endl;
    return returnToWelcome;
}
