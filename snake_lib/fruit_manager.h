#ifndef INCLUDE_FRUIT_MANAGER_H
#define INCLUDE_FRUIT_MANAGER_H




#include <CSFML/Graphics.h>
#include "snake.h"
#include "constants.h"



typedef struct FruitManager_S
{
    SnakeCell Fruit;
} FruitManager;


int FruitManager_Init(FruitManager* FM);

void FruitManager_ChangeFruitPosition(FruitManager* FM , sfVector2i Bounds , Snake* S);

int FruitManager_CheckTailCollision(SnakeCell* Fruit , Snake* S);

int FruitManager_CheckCollision(FruitManager* FM , Snake* S);

void FruitManager_DrawFruit(FruitManager* FM , sfRenderWindow* W);




void FruitManager_Destroy(FruitManager* FM);



#endif