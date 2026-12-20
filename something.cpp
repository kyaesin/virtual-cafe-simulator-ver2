#include "raylib.h"
#include "raymath.h"
#include <string>
#include <iostream>

using namespace std;


int main() {

InitWindow(1500, 750, "a window");
// rec construtor parameters
float recX = 400;
float recY = 500;
float recW = 20;
float recH = 30;
// rectangle titled rec
Rectangle rec = {recX, recY, recW, recH};
// to see if the rectangle is picked up
bool recPressed = false;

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

   if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && (CheckCollisionPointRec(mousePosition, rec))){
            recPressed = true;
            mouseOffset = (Vector2) { rec.x - mousePosition.x, rec.y - mousePosition.y };
        }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && recPressed) {recPressed = false;}
    
    if (recPressed) {
        rec.x = mousePosition.x + mouseOffset.x;
        rec.y = mousePosition.y + mouseOffset.y;
    }


            
        
   
    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangleRec (rec, textColor);
    DrawText("I Love You Gays", 500, 10, 50, textColor);
    EndDrawing();
}

   CloseWindow();

    return 0;
}






    


