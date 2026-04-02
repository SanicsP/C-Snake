#include "fruit_manager.h"
#include <stdlib.h>
#include <time.h>

int FruitManager_Init(FruitManager* FM) {
    
    FM->Fruit.shape = sfRectangleShape_create();
    
    if(FM->Fruit.shape == NULL) {
        return -1;
    }

    sfRectangleShape_setSize(FM->Fruit.shape , (sfVector2f) {50.0f , 50.0f});
    sfRectangleShape_setFillColor(FM->Fruit.shape , (sfColor) {.r = 119, .g = 44, .b = 168 , .a=255});

    sfRectangleShape_setPosition(FM->Fruit.shape , (sfVector2f){2.0f*50.f , 2.0f*50.f});

    FM->Fruit.position = (sfVector2i){2 , 2};

    return 0;
}

void FruitManager_ChangeFruitPosition(FruitManager* FM , sfVector2i Bounds , Snake* S) {

    srand(time(NULL));

    int PreviousX = FM->Fruit.position.x;
    int PreviousY = FM->Fruit.position.y;
    int XCoord = 0;    
    int YCoord = 0;
    do {

        XCoord = rand() % Bounds.x;    
        YCoord = rand() % Bounds.y;    
        
        FM->Fruit.position = (sfVector2i){XCoord , YCoord};   
        sfRectangleShape_setPosition(FM->Fruit.shape , (sfVector2f){XCoord * TAIL_SIZE , YCoord*TAIL_SIZE});

    } while(PreviousX == XCoord , PreviousY == YCoord || FruitManager_CheckTailCollision(&FM->Fruit , S));


}

int FruitManager_CheckCollision(FruitManager* FM , Snake* S) {
    
    SnakeCell* Head = &S->Cells[0];
    SnakeCell* Fruit = &FM->Fruit;
    
    if(Head->position.x == Fruit->position.x && Head->position.y == Fruit->position.y) return 1;
    
    return 0;
}

int FruitManager_CheckTailCollision(SnakeCell* Fruit , Snake* S) {
    
    for(int i = 1 ; i < MAX_TAILS ; i++) {
        SnakeCell* TailCell = &S->Cells[i]; 

        if(VectorEqual(TailCell->position , V2I_INACTIVE)) break;

        if(VectorEqual(Fruit->position , TailCell->position)) return 1;
    }

    return 0;
}


void FruitManager_DrawFruit(FruitManager* FM , sfRenderWindow* W) {
    sfRenderWindow_drawRectangleShape(W , FM->Fruit.shape , NULL);
}

void FruitManager_Destroy(FruitManager* FM) {
    sfRectangleShape_destroy(FM->Fruit.shape);    
}