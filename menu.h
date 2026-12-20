#ifndef MENU_H
#define MENU_H
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "character.h"
using namespace std;

class Menu{

    private:
    string name;
    bool IsConvBoxOpen = false;
    int dialogueIndex = 0;
    int playerChoiceOfDialogue = 0;

    double startTime = 0.0;
    double currentTime = 0.0;
    double elapsedTime = 0.0;
    /*This portion is entirely made with the help of chatpgt as I was struggling with syntax how to read from files*/
    vector<string> menuNames;
    vector<string> menuPrices;
    string customerOrder;
    bool orderFound = false; 
    int assignedTable = 0;

   
    public:
    Menu();
    void conversationBox(); // where text based conversation takes place
    void OpenConversation(); // change false --> true
    void CloseConversation();
    bool GetConversationBoxStatus(); // get the current value 
    void DrawRectangleWindow();
    void startConversation();
    void MenuBoard(); // Draw my menu board
    void LoadMenu(); // read from menu file 
    
    
};

#endif
/*
OpenConversation() was created by chatgpt as I couldn't able to keep my conversation box open
I asked what's wrong with my code explain after giving me menu.cpp and game.cpp IsKeyPressed part
It generated: 
"Your thinking is:
1. Player presses C.
2. conversationOpen changes to true.
3. If conversationOpen is true, call m.conversationBox().
4. Since the Boolean stays true, the box keeps drawing every frame."

*/