#include "snake.h"

void Snake_Init(Snake* S) {

    S->Direction = V2I_LEFT;
    SnakeCell* Head = &S->Cells[0];
    
    Head->shape = sfRectangleShape_create();
    
    sfRectangleShape_setSize(Head->shape , (sfVector2f){TAIL_SIZE , TAIL_SIZE});
    
    sfRectangleShape_setFillColor(Head->shape , getRandomColor());

    Snake_SetTailPosition(Head , (sfVector2i){5 , 5});

    


    S->CurrentSize = 1;

    for(int i = 1 ; i < MAX_TAILS ; i++) {
        
        S->Cells[i].position = V2I_INACTIVE;

        S->Cells[i].shape = sfRectangleShape_create();
        
        sfRectangleShape_setSize(S->Cells[i].shape , (sfVector2f){TAIL_SIZE*1.f , TAIL_SIZE*1.f});
        
        sfRectangleShape_setPosition(S->Cells[i].shape , (sfVector2f){0.f,0.f});

        sfRectangleShape_setFillColor(S->Cells[i].shape , sfGreen);

    }

    
}

void Snake_Update(Snake* S) {
    
    sfVector2i PreviousPos = S->Cells[0].position; 
    
    _Snake_Move(S);
    
    _Snake_Move_Tails(S , PreviousPos);
    
    if(Snake_CheckSelfColision(S)) {
        printf("Snake Death\n");
        S->IsDead = 1;
    }

    Snake_LoopBounds(S);

}
 
void Snake_Draw(Snake* S, sfRenderWindow* W) {
    
    for(int i = 0 ; i < MAX_TAILS ; i++) {
        
        SnakeCell* cell = &S->Cells[i];

        if(cell->position.x == V2I_INACTIVE.x && cell->position.y == V2I_INACTIVE.y) break;

        sfRenderWindow_drawRectangleShape(W , cell->shape , NULL);
    }
}

void Snake_SetTailPosition(SnakeCell* Tail , sfVector2i NewPosition) {
    Tail->position = NewPosition;
    sfRectangleShape_setPosition(Tail->shape , (sfVector2f){NewPosition.x * TAIL_SIZE , NewPosition.y* TAIL_SIZE});

}

sfVector2i Snake_BindDirections(sfVector2i Previous)
{
    if(sfKeyboard_isKeyPressed(sfKeyUp) && !(Previous.x == V2I_DOWN.x && Previous.y == V2I_DOWN.y)) return V2I_UP;
    if(sfKeyboard_isKeyPressed(sfKeyDown) && !(Previous.x == V2I_UP.x && Previous.y == V2I_UP.y)) return V2I_DOWN;
    if(sfKeyboard_isKeyPressed(sfKeyRight) && !(Previous.x == V2I_LEFT.x && Previous.y == V2I_LEFT.y)) return V2I_RIGHT;
    if(sfKeyboard_isKeyPressed(sfKeyLeft) && !(Previous.x == V2I_RIGHT.x && Previous.y == V2I_RIGHT.y) ) return V2I_LEFT;

    return Previous;

}

SnakeCell* Snake_GetHead(const Snake* S)
{
    return &S->Cells[0];
}

void Snake_Destroy(Snake* S){
    for(int i = 0 ; i < MAX_TAILS ; i++) {
        sfRectangleShape_destroy(S->Cells[i].shape);
    }
}

int Snake_CheckSelfColision(Snake* S) {
    SnakeCell* Head = S->Cells;

    for(int i = 1 ; i < MAX_TAILS ; i++) {
        SnakeCell* Cell = &S->Cells[i];
        if(Cell->position.x == V2I_INACTIVE.x && Cell->position.y == V2I_INACTIVE.y) break;

        if(Head->position.x == Cell->position.x && Head->position.y == Cell->position.y) return 1;
    }

    return 0;
}

void Snake_LoopBounds(Snake* S) 
{
    SnakeCell* Head = Snake_GetHead(S);

    if(Head->position.x >= SPACE_BOUNDS.x)
        Head->position.x = 0;
    if(Head->position.x < 0) {
        Head->position.x = SPACE_BOUNDS.x;
    }

    if(Head->position.y >= SPACE_BOUNDS.y)
        Head->position.y = 0;
    if(Head->position.y < 0) {
        Head->position.y = SPACE_BOUNDS.y;
    }
}



void _Snake_Move(Snake* S) {
    SnakeCell* Head = Snake_GetHead(S);

    S->Direction = Snake_BindDirections(S->Direction);

    sfVector2i newPosition = {
        .x = Head->position.x + S->Direction.x,
        .y = Head->position.y + S->Direction.y 
    };

    Snake_SetTailPosition(Head , newPosition);

}

void _Snake_Move_Tails(Snake* S , sfVector2i HeadPreviousPos) {
    

    sfVector2i PreviousPosition = HeadPreviousPos;

    for(int i = 1 ; i < MAX_TAILS ; i++) {
        
        SnakeCell* Cell = &S->Cells[i];
        
        if(Cell->position.x == V2I_INACTIVE.x && Cell->position.y == V2I_INACTIVE.y) break;

        sfVector2i temp = Cell->position;

        Snake_SetTailPosition(Cell , PreviousPosition);

        PreviousPosition = temp;


    }
}


void _Snake_AddTail(Snake* S) {

    for(int i = 1 ; i < MAX_TAILS ; i++) {
        
        SnakeCell* Cell = &S->Cells[i];
        
        if(Cell->position.x == V2I_INACTIVE.x && Cell->position.y == V2I_INACTIVE.y) {
            Snake_SetTailPosition(Cell , V2I_READY);
            sfRectangleShape_setFillColor(Cell->shape , getRandomColor());
            printf("taill added\n");
            S->CurrentSize++;
            break;
        }

    }

}

sfColor getRandomColor() {
    
    
    uint8_t R = rand() % 256;
    
    uint8_t G = rand() % 256;
    
    uint8_t B = rand() % 256;

    return (sfColor){
        .r = R ,
        .g = G ,
        .b = B ,
        .a = 255
    };

}

void Snake_Crazyness(Snake* S)
{
    for(int i = 1 ; i < S->CurrentSize ; i++) {
        
        SnakeCell* Cell = &S->Cells[i];
        
        int X = rand() % TAIL_SIZE;
        
        int Y = rand() % TAIL_SIZE;

        //sfRectangleShape_setSize(Cell->shape , (sfVector2f){X , Y});
        sfRectangleShape_setFillColor(Cell->shape , getRandomColor());

    }
}


void _Snake_Debug_AddTail(Snake* S) {
    if(sfKeyboard_isKeyPressed(sfKeyA)) {
        _Snake_AddTail(S);
    }
}