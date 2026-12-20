#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include "assets.h"
#include "raylib.h"
#include "menu.h"
using namespace std;

Menu::Menu(){
    srand(time(0));
}
void Menu::OpenConversation(){
    IsConvBoxOpen = true;
}
void Menu::CloseConversation(){
    IsConvBoxOpen = false;
}

bool Menu::GetConversationBoxStatus(){
    return IsConvBoxOpen;
}

void Menu::startConversation(){

    DrawTextEx(cafeFont,"Press C to start conversation", {940, 495}, 30, 1, BLACK);
          if(IsKeyPressed(KEY_C)){
                OpenConversation();
          }
          if(GetConversationBoxStatus()){
                conversationBox();
          }
}

void Menu::DrawRectangleWindow(){
    Rectangle window = {200,650,1200,250};
    DrawRectangleRounded(window, 0.15,10,CREAM);
    // the purpose of this function to draw a rounded rectangle window to start conversation
}
/*
 For finding exact coordinates of the counter from the image I had used Chatgpt
 Question asked: What's the coordinates of the circle place in the image? "I uploaded the background image to find get almost accurate points"
 openAI generated me: 
    {320,450,920,220} --> as I strictly mentioned to keep texts as short as possible
    This chat focused only on finding cooridinate points

*/

void Menu::LoadMenu(){
    ifstream inFS;
    string foodName;
    string foodPrice;

    inFS.open("menu.txt");
    if(!inFS.is_open()){
        cout << "could not open file menu.txt. " << endl;
        return; // as void function so it will simply exits the function if file couldn't be opened. 
    }

    while(getline(inFS,foodName) && getline(inFS,foodPrice)){
        menuNames.push_back(foodName);
        menuPrices.push_back(foodPrice);
    }
    inFS.close();
}


void Menu::MenuBoard(){
    Rectangle menuBoard = {1520,0,400,300};
    DrawRectangleRounded(menuBoard, 0.15,10,CREAM);
    DrawTextEx(cafeFont,"Our Menu", {1650, 10}, 45 ,1, LATTE);
    for(int i = 0; i < menuNames.size(); i++){
        DrawTextEx(cafeFont, menuNames.at(i).c_str(),
                   {1570.0f, static_cast<float>(70 + i * 35)}, 30, 1, LATTE);
        DrawTextEx(cafeFont, menuPrices.at(i).c_str(),
                   {1810.0f, static_cast<float>(70 + i * 35)}, 30, 1, LATTE);
    }  
    /*Asked Chatgpt: how to print vector values on the y cooridinates separately
     generated answer: (70 + i * 35)
    
    */ 
    /* Test process before input file
    DrawText("Latte",1170,70,25,LATTE);
    DrawText("$4.50",1410,70,25,LATTE);*/
}

void Menu::conversationBox(){
    
    
    DrawRectangleWindow();
    /*-----------------------------------------------Stage 0 : The dialogues come with window-------------------------------------------------------------------------------------*/
    if(dialogueIndex == 0){
        DrawText("Barista:  Welcome to our cafe! How are you doing today?", 260, 660, 28, LATTE);
        DrawText("Enter to Continue OR Backspace to Exit", 920,875,20,LATTE);
    }
    /*--------------------------------------------------Stage 1 : Customer can choose options about their response-------------------------------------------------------------*/
    else if(dialogueIndex == 1){
    DrawText("Choose a Choice or Press Backspace to Exit", 260, 660, 28, LATTE);
    DrawText("Press 1 -> I am good, thanks!", 260, 690, 28, LATTE);
    DrawText("Press 2 -> I am okay.", 260, 720, 28, LATTE);
    DrawText("Press 3 -> I am not feeling well", 260, 750, 28, LATTE);
    DrawText("Press any Number to Continue OR Backspace to Exit",800,875,20,LATTE);
        /*-----------------------------Customer will press either 1, 2 or 3 to continue----------------------------------------------------------------------------------*/
            if(IsKeyPressed(KEY_ONE)){
                playerChoiceOfDialogue = 1; 
                dialogueIndex = 2;
            }
            else if(IsKeyPressed(KEY_TWO)){
                playerChoiceOfDialogue = 2;
                dialogueIndex = 2;

            }
            else if(IsKeyPressed(KEY_THREE)){
                playerChoiceOfDialogue = 3;
                dialogueIndex = 2; 
            }
    
    }
    /*------------------------------------Customer choose an option first and it shows on the window----------------------------------------------------------------*/
    else if(dialogueIndex == 2){
        if(playerChoiceOfDialogue == 1){
                DrawText("Customer:  I am good. Thanks!", 260, 660, 28, SAGE);    
            } 
            else if(playerChoiceOfDialogue == 2){
                DrawText("Customer:  I am okay.", 260, 660, 28, SAGE);
            }
            else if(playerChoiceOfDialogue == 3){
                DrawText("Customer:  I am not feeling well.", 260, 660, 28, SAGE);
            }
            DrawText("Enter to Continue OR Backspace to Exit", 920,875,20,LATTE);
        }

    /*-------------------------------------------Stage 2: Barista Responds----------------------------------------------------------------------------------------*/
    else if(dialogueIndex == 3){
        if(playerChoiceOfDialogue == 3){
            DrawText("Barista: Oh, I'm sorry to hear that. I hope things get a little better for you.", 260, 660, 28, LATTE);
            DrawText("Maybe a treat can uplift you mood! What do you like to have?", 260, 690,28, LATTE);
        }else{
             DrawText("Barista: That's alright! What would you like to order?", 260, 660, 28, LATTE);
        }
        DrawText("Enter to Continue OR Backspace to Exit", 920,875,20,LATTE);
    }
    /*-------------------------------------------Stage 3: User Input----------------------------------------------------------------------------------------*/
    else if(dialogueIndex == 4){

        DrawText("Write down your order(Press B button to write again): ", 260, 660, 28, LATTE);
        DrawText("Enter to Continue OR Backspace to Exit", 920,875,20,LATTE);
        int words = GetCharPressed();

        while(words > 0){
            customerOrder = customerOrder + static_cast<char>(words);
            words = GetCharPressed();
        }
        DrawText(customerOrder.c_str(), 260, 690, 28, SAGE);
        
        if(IsKeyPressed(KEY_B) && !customerOrder.empty()){
            customerOrder.pop_back();
        }
    }
     /*-------------------------------------------Stage 4: Barista checks and responds----------------------------------------------------------------------------------------*/

    else if(dialogueIndex == 5){

        for(int i = 0; i < menuNames.size(); i++){
            // checks with file data whether the food is available or not
            if(customerOrder == menuNames.at(i)){
                orderFound = true; 
                /*Asked chagpt how to keep trace of whether food is available or not
                    generated answer: create a bool variable!
                */
                break;
            }
        }

    if(orderFound){
        if(assignedTable == 0){
                 assignedTable = rand() % 7 + 1;
        } 
        /*This part is taken from chatgpt as I couldn't understand why my random function was working nonstop
        Question asked: what's wrong
        Generated Answer: 
        - Initially, assignedTable is 0.
        - The program randomly chooses a table.
        - The variable stores that number.
        - On the next frame, it won't generate another number because assignedTable is no longer 0.
        */
       
        DrawText("Barista: Oh, great choice!", 260, 660, 28, LATTE);
        DrawText("Your order will be ready within five minutes.", 260, 690, 28, LATTE);
        DrawText(TextFormat("Yo can take Table Number %d. It is empty!",assignedTable), 260, 720, 28, LATTE);
        DrawText("Press Enter to close the conversation.", 260, 750, 28, LATTE);
        if(IsKeyPressed(KEY_ENTER)){
            CloseConversation();
            dialogueIndex = 0;
            playerChoiceOfDialogue = 0;
            assignedTable = 0;
            customerOrder.clear();
            return;
        }
        
    }else{
        DrawText("Barista: Sorry, we don't have that on the menu.", 260, 720, 28, LATTE);
        DrawText("Please try something else!", 260, 750, 28, LATTE);
        DrawText("Press Enter to try again(Press Q to write again).", 260, 780, 28, LATTE);
        DrawText("Enter to Continue OR Backspace to Exit", 920,875,20,LATTE);
    }
    
        if (IsKeyPressed(KEY_Q))
    {
        customerOrder.clear();
        dialogueIndex = 4;
    }
    }
    /*----------------------------------Enter button to move forward with dialogue boxes*--------------------------------------------------------------------*/
    if(IsKeyPressed(KEY_ENTER)){
        if(dialogueIndex == 0 || dialogueIndex == 2 || dialogueIndex == 3 || dialogueIndex == 4 || dialogueIndex == 5){
            dialogueIndex++;
        }  
    }

    /*Backspace button to remove conversation*/
    if(IsKeyPressed(KEY_BACKSPACE)){
        CloseConversation();
        dialogueIndex = 0;
        playerChoiceOfDialogue = 0;
    }
}
































/* Those are experimental codes before taking help from AI and those are very complicated and didn't work  */
    /*
    if(GetConversationBoxStatus() && dialogueIndex >= 2 && playerChoiceOfDialogue == 3){
    DrawText("Barista: Oh, I'm sorry to hear that. I hope things get a little better for you.", 280, 460, 28, LATTE); // Dialogue has taken from chatgpt at this moment

    }else if(GetConversationBoxStatus() && dialogueIndex >= 2  && (playerChoiceOfDialogue == 1 || playerChoiceOfDialogue == 2)){
         DrawText("Barista: That's alright! What would you like to order?", 280, 460, 28, LATTE);
    }
    
    
*/

