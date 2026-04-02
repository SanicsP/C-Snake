#include "snake_game.h"

#include <CSFML/Graphics.h>
#include "fruit_manager.h"


int Game_Init(Game* G) {
    
    G->Timer = sfClock_create();
    
    if(G->Timer == NULL) return -1;

    G->state = RUNNING;
    
    printf("attempt window...\n");
    G->VideoMode = (sfVideoMode){
        .size.x = SCREEN_WIDTH,
        .size.y = SCREEN_HEIGHT
    };

    
    G->Window = sfRenderWindow_create(G->VideoMode , "Snake Game" , sfDefaultStyle , 0 , NULL);


    if(!G->Window) {
        printf("[GAME] Error when initializing the window");
        return -1;
    }

    G->GameFont = sfFont_createFromFile("res/Oswald.ttf");

    if(!G->GameFont) {
        printf("[GAME] Unable to load fonts... \n");
        return -1;
    }

    G->ScoreText = sfText_create(G->GameFont);

    if(!G->ScoreText) {
        printf("[GAME] Unable to load text... \n");
        return -1;
    }

    sfText_setString(G->ScoreText , "hello world");

    sfText_setCharacterSize(G->ScoreText , 24);

    sfText_setFillColor(G->ScoreText , sfRed);

    sfText_setStyle(G->ScoreText , sfTextUnderlined | sfTextBold);


    G->Player = (Snake){
        .IsDead = false
    };

    Snake_Init(&G->Player);

    FruitManager_Init(&G->FruitSystem);

    FruitManager_ChangeFruitPosition(&G->FruitSystem , SPACE_BOUNDS , &G->Player);

    G->score = 0;


    return 0;

}


int Game_Loop(Game* G) {

    sfRenderWindow_setFramerateLimit(G->Window , 10);

    while(sfRenderWindow_isOpen(G->Window)) {

        while(sfRenderWindow_pollEvent(G->Window , &G->Event)) {
            if(G->Event.type == sfEvtClosed) {
                sfRenderWindow_close(G->Window);
            }

            if(G->Event.type == sfEvtKeyReleased) {
                if(G->Event.key.code == sfKeyA) {
                    //_Snake_AddTail(&G->Player);
                    printf("request for add taill\n");
                }
            }
        }

        switch(G->state) {
            case RUNNING : 
                Game_Update(G);
                break;
            case PAUSE :
                continue; 
                break;
            case STOPED :
                sfRenderWindow_close(G->Window);
                break;
        }
        

        sfRenderWindow_clear(G->Window , sfBlack);
        
        _Game_Draw(G);

        sfRenderWindow_display(G->Window);

    }

    return 0;
}

void Game_Update(Game* G) {
    
    Snake_Update(&G->Player);
    
    if(FruitManager_CheckCollision(&G->FruitSystem , &G->Player)) {
        
        G->score++;
        

        char buffer[128];
        
        snprintf(buffer , 128 , "SCORE %u" , G->score);

        sfText_setString(G->ScoreText , buffer);

        

        printf("fruit eat , score %u \n" , G->score);

        FruitManager_ChangeFruitPosition(&G->FruitSystem , SPACE_BOUNDS , &G->Player);
        _Snake_AddTail(&G->Player);
    }

    if(G->Player.IsDead) {
        G->state = STOPED;
    }

    if(sfTime_asSeconds(sfClock_getElapsedTime(G->Timer)) >= 0.05f) {
        Snake_Crazyness(&G->Player);
        sfClock_restart(G->Timer);
        sfText_setFillColor(G->ScoreText ,getRandomColor());
    }


}

void _Game_Draw(Game* G)
{
    Snake_Draw(&G->Player , G->Window);
    FruitManager_DrawFruit(&G->FruitSystem , G->Window);
    sfRenderWindow_drawText(G->Window , G->ScoreText , NULL);
}

void Game_FreeRessources(Game* G) {
    sfRenderWindow_destroy(G->Window);
    Snake_Destroy(&G->Player);
    FruitManager_Destroy(&G->FruitSystem);
    sfClock_destroy(G->Timer);
    sfFont_destroy(G->GameFont);
    sfText_destroy(G->ScoreText);

    printf("SNAKE : All ressources cleaned !\n");

}