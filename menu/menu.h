#pragma once
#include "raylib.h"

#define OPTION_SIZE_X 220
#define OPTION_SIZE_Y 70
#define PADDING (OPTION_SIZE_Y + 20)
#define OPTION_FONT_SIZE 30
#define SELECTOR_COOLDOWN 140

//play
    //modifica aereo
    //opzioni
    //modifica nome

enum Options{
    Play    = 0,
    Garage  = 1,
    Options = 2,
    Profile = 3
};

typedef struct Option{
    int id;
    bool selected;
    char text[32];
}Option;

typedef struct Menu{
    Option options[8];
    int optionNumber;
    int optionSelected;
    float selectorCoolDown;
}Menu;


Menu buildMenu();
Option buildOption(char* text);
void addOption(Menu* menu, Option option);
void displayMenu(Menu* menu);
void drawOption(Option* option, Vector2 pos, Vector2 size, int borderThickness, Color outerColor, Color innerColor);
void moveUps(Menu* menu);
void moveDown(Menu* menu);
bool isSelectorReady(Menu* menu);
void reduceSelectorCoolDown(Menu* menu);
void executeOption(Menu* menu);

