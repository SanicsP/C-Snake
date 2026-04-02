#ifndef INCLUDE_SNAKE_H    
#define INCLUDE_SNAKE_H
    
    #include <CSFML/Graphics.h>
    
    #include<stdio.h>
    #include <time.h>

    #include "constants.h"
    

    #define V2I_RIGHT (sfVector2i){1 , 0}
    #define V2I_LEFT (sfVector2i){-1 , 0}
    #define V2I_UP (sfVector2i){0 , -1}
    #define V2I_DOWN (sfVector2i){0 , 1}

    #define V2I_INACTIVE (sfVector2i){-1000 , -1000}
    #define V2I_READY (sfVector2i){-10 , -10}


    typedef struct SnakeCell_S {
        sfVector2i position;
        sfRectangleShape* shape;
    } SnakeCell;

    typedef struct Snake_S {
        SnakeCell Cells[MAX_TAILS];
        size_t CurrentSize;
        sfVector2i Direction;
        bool IsDead;
    } Snake;

    
    void Snake_Init(Snake* S);

    void Snake_Update(Snake* S);
    
    void Snake_SetTailPosition(SnakeCell* Tail , sfVector2i NewPosition);

    sfVector2i Snake_BindDirections(sfVector2i Previous);

    SnakeCell* Snake_GetHead(const Snake* S);

    void Snake_Draw(Snake* S, sfRenderWindow* W);
    
    void Snake_Destroy(Snake* S);

    int Snake_CheckSelfColision(Snake* S);

    void Snake_LoopBounds(Snake* S);

    void _Snake_Debug_AddTail(Snake* S);
    
    void _Snake_Move(Snake* S);

    void _Snake_Move_Tails(Snake* S, sfVector2i HeadPreviousPos);

    void _Snake_AddTail(Snake* S);

    sfColor getRandomColor();

    int Snake_IsCellActive(SnakeCell Cell);

    void Snake_Crazyness(Snake* S);

#endif

