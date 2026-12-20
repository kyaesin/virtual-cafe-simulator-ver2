#include "raylib.h"
#include "raymath.h"
#include <string>
#include <iostream>

using namespace std;

void coffee::run() {
    
    InitWindow(1500, 750, "a window");

    Texture2D coffee = LoadTexture("coffee.png");
        if (coffee.id == 0) {
            CloseWindow();
        }

    // rec construtor parameters
    float recX = 400;
    float recY = 500;
    float recW = 20;
    float recH = 30;
    // rectangle titled rec
    Rectangle rec = {recX, recY, recW, recH};
    Rectangle recArea = { 800, 500, recW + 5.0f, recH + 5.0f };
    // to see if the rectangle is picked up
    bool recPressed = false;

    bool closeText = false;

    SetTargetFPS(60);


    Color textColor = RED;
    // keep track of offset of mouse
    Vector2 mouseOffset = { 0.0f, 0.0f };

    while(!WindowShouldClose()){
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        textColor = PINK;
    }

   if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        textColor = RED;
    }

    //    gets mouse x and y
    Vector2 mousePosition = GetMousePosition();
    bool recPlaced = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && (CheckCollisionPointRec(mousePosition, rec))){
            recPressed = true;
            mouseOffset = (Vector2) { rec.x - mousePosition.x, rec.y - mousePosition.y };
        }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && recPressed) {
        recPressed = false;
    }
    
    if (recPressed) {
        rec.x = mousePosition.x + mouseOffset.x;
        rec.y = mousePosition.y + mouseOffset.y;
    }

    Rectangle RecCol = GetCollisionRec(recArea, rec);
    if (RecCol.width == rec.width && RecCol.height == rec.height) {
        recPlaced = true;
    }

    if(IsKeyPressed(KEY_T)) {
        closeText = true;
    }
        
   
    BeginDrawing();
    ClearBackground(BLACK);
    
    Rectangle source = { 0, 0, (float)coffee.width, (float)coffee.height };
    Rectangle dest   = { 0, 0, 1540, 1016 };
    

    DrawRectangleLinesEx(recArea, 2.0f, recPlaced ? GREEN : RED);

    if (!recPressed) {DrawTexturePro(coffee, source, rec, {0, 0}, 0.0f, WHITE);}
    if (recPressed) {DrawTexturePro(coffee, source, rec, {0, 0}, 0.0f, WHITE);}

    if((!closeText) && (recPlaced)) {
        DrawRectangle(500, 40, 500, 50, WHITE);
        DrawText("Thank you for your patronage", 510, 60, 20, BROWN);
    }
    if(closeText) {
        DrawRectangle(500, 40, 500, 50, BLACK);
        DrawText("Thank you for your patronage", 510, 60, 20, BLACK);
    }

    DrawText("I Love You Gays", 500, 10, 50, textColor);
    EndDrawing();
    }

    UnloadTexture(coffee);
    CloseWindow();

    return 0;
}
