#include "raylib.h"
#include "raymath.h"
#include "coffee.h"
#include "assets.h"
#include <string>
#include <iostream>
using namespace std;
/**
Citation : https://www.raylib.com/examples/shapes/loader.html?name=shapes_drag_puzzle 
We used this example to make the coffee draggable and make the box red or green. 
*/

void Coffee::run() {
    
    InitWindow(1500, 750, "Coffee is READY!");

    Texture2D coffee = LoadTexture("image/coffee.png");
        if (coffee.id == 0) {
            CloseWindow();
        }

    // rec construtor parameters
    float recX = 400;
    float recY = 500;
    float recW = 240;
    float recH = 240;
    // rectangle titled rec
    Rectangle rec = {recX, recY, recW, recH};
    Rectangle recArea = { 800, 300, recW + 50.0f, recH + 50.0f };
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
        textColor = ESPRESSO;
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

    // if(IsKeyPressed(KEY_T)) {
    //     closeText = true;
    // }
    Rectangle textBg = {500, 275, 400, 80};
    BeginDrawing();
    ClearBackground(BEIGE);
    
    Rectangle source = { 0, 0, (float)coffee.width, (float)coffee.height };
    Rectangle dest   = { 0, 0, 1540, 1016 };
    

    DrawRectangleLinesEx(recArea, 2.0f, recPlaced ? GREEN : RED);

    if (!recPressed) {DrawTexturePro(coffee, source, rec, {0, 0}, 0.0f, WHITE);}
    if (recPressed) {DrawTexturePro(coffee, source, rec, {0, 0}, 0.0f, WHITE);}

    if((!closeText) && (recPlaced)) {
        DrawRectangleRounded(textBg, 0.15, 10, SAGE);
        DrawText("Thank you for your patronage!", 510, 285, 20, WHITE);
        DrawText("Click ESC to quit the game!", 510, 315, 20, WHITE);
    }

    // if(closeText) {
    //     DrawRectangle(500, 375, 500, 50, BLACK);
    //     DrawRectangleRounded(Rectangle rec, float roundness, int segments, Color color);    
    //     DrawText("Thank you for your patronage", 510, 385, 20, BLACK);
    // }

    DrawText("Drag The Coffee to the Box", 450, 10, 50, textColor);
    EndDrawing();
    }

    UnloadTexture(coffee);
    CloseWindow();

    return;
}
