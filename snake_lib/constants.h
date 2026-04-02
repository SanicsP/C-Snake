#ifndef INCLUDE_CONSTANTS_H
#define INCLUDE_CONSTANTS_H

    #define MAX_TAILS 1000
    #define TAIL_SIZE 50
    
    #define SPACE_WIDTH 12
    #define SPACE_HEIGHT 12

    #define SCREEN_WIDTH TAIL_SIZE * SPACE_WIDTH
    #define SCREEN_HEIGHT TAIL_SIZE * SPACE_HEIGHT


    #define SPACE_BOUNDS (sfVector2i){SPACE_WIDTH , SPACE_HEIGHT}

    #define MAX_FRUITS 30

    #define VectorEqual(V1 , V2) V1.x == V2.x && V1.y == V2.y 
#endif

