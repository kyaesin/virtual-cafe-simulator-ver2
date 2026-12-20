#ifndef FURNITURE_H
#define FURNITURE_H

#include "character.h"

class Counter {

    public:
     //void RecDraw(); // void DrawRectangle(int posX, int posY, int width, int height, Color color); 
     bool CheckCollision(Character& player);
    private:
    int counterX = 920;
    int counterY = 450;
    int counterWidth = 150;
    int counterHeight = 45;

};

/*
 For finding exact coordinates of the counter from the image I had used Chatgpt
 Question asked: What's the coordinates of the circle place in the image? "I uploaded the background image to find get almost accurate points"
 openAI generated me: 
    {760,450} --> as I strictly mentioned to keep texts as short as possible
    This chat focused only on finding cooridinate points

*/


#endif