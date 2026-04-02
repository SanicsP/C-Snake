#ifndef INCLUDE_GAME_H
#define INCLUDE_GAME_H

    #include <stdio.h>
    #include <inttypes.h>
    #include "snake.h"
    #include "fruit_manager.h"
    #include "constants.h"

    



    typedef enum GAME_STATE_E {
        RUNNING , 
        PAUSE , 
        STOPED
    } GAME_STATE;


    typedef struct Game_S {
        sfVideoMode VideoMode;
        sfRenderWindow* Window;
        sfEvent Event;

        sfTexture* GameTexture;

        uint8_t ImageArray[SCREEN_HEIGHT * SCREEN_WIDTH * 4];
        

        Snake Player;

        FruitManager FruitSystem;

        GAME_STATE state;

        sfClock* Timer;

        uint64_t score;

        sfFont* GameFont;

        sfText* ScoreText;

    }Game;


    


    int Game_Init(Game* G);

    int Game_Loop(Game* G);

    void Game_Update(Game* G);

    void _Game_Draw(Game* G);

    void Game_FreeRessources(Game* G);


#endif