#include "menu.h"
#include <string.h>

const Vector2 optionSize = {OPTION_SIZE_X, OPTION_SIZE_Y};


Menu buildMenu(){
    Menu newMenu = {0};
    return newMenu;
}

Option buildOption(char* text){
    Option newOption = {0};

    strcpy(newOption.text, text);

    return newOption;
}

void addOption(Menu* menu, Option option){
    

    menu->options[menu->optionNumber] = option;
    menu->options[menu->optionNumber].id = menu->optionNumber;
    menu->optionNumber++;

    if(menu->optionNumber == 1){
        menu->options[0].selected = true;
    }
}

void displayMenu(Menu* menu){
    //play
    //modifica aereo
    //opzioni
    //modifica nome

    for(int i = 0; i < menu->optionNumber; i++){
        drawOption(&menu->options[i], (Vector2){100, 100 + PADDING * i}, optionSize, 6, RED, BLUE);
    }
}

/*
void drawOptionCenter(char* text, Vector2 center, Vector2 size, int borderThickness, Color outerColor, Color innerColor){
    DrawRectangle(SCREEN_WIDTH / 2 - offsetX, SCREEN_HEIGHT - 120 - offsetY, 225, 120, RED);
    DrawRectangle(SCREEN_WIDTH / 2 - offsetX + 5, SCREEN_HEIGHT - 110 - 5  - offsetY, 215, 110, BLACK);
    drawPlayerSpeed(&player->completeJet, SCREEN_WIDTH / 2 - offsetX + 8,  SCREEN_HEIGHT - 120 - offsetY + 8, fontSize);
}*/

void drawOption(Option* option, Vector2 pos, Vector2 size, int borderThickness, Color outerColor, Color innerColor){
    Color fontColor = RED;
    if(option->selected){
        innerColor = BLUE;
        outerColor = YELLOW;
        fontColor = WHITE;
    }
    
    DrawRectangle(pos.x, pos.y, size.x, size.y, outerColor);
    Vector2 innerRectanglePos = {pos.x + borderThickness / 2, pos.y + borderThickness / 2};
    Vector2 innerRectangleSize = {size.x - borderThickness, size.y - borderThickness};
    DrawRectangle(innerRectanglePos.x, innerRectanglePos.y, innerRectangleSize.x, innerRectangleSize.y, innerColor);
    int innerPadding = (innerRectangleSize.y - OPTION_FONT_SIZE) / 2; 
    DrawText(option->text, pos.x + innerPadding,  pos.y + innerPadding, OPTION_FONT_SIZE, fontColor);
}

void moveUps(Menu* menu){
    if(!isSelectorReady(menu)){
        return;
    }

    menu->options[menu->optionSelected].selected = false;
    menu->optionSelected++;

    if(menu->optionSelected >= menu->optionNumber){     
        menu->optionSelected = 0;  
    }

    menu->options[menu->optionSelected].selected = true;
}


void moveDown(Menu* menu){
    if(!isSelectorReady(menu)){
        return;
    }

    menu->options[menu->optionSelected].selected = false;
     menu->optionSelected--;

    if(menu->optionSelected < 0){     
        menu->optionSelected = menu->optionNumber - 1;  
    }

   
    menu->options[menu->optionSelected].selected = true;
}

bool isSelectorReady(Menu* menu){
    if(menu->selectorCoolDown <= 0){
        menu->selectorCoolDown = SELECTOR_COOLDOWN;
        return true;
    }

    return false;
}

void reduceSelectorCoolDown(Menu* menu){
    if(menu->selectorCoolDown <= 0){
        return;
    }

    menu->selectorCoolDown -= 1000 / GetFPS();
}

