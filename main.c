#include <CSFML/Window.h>
#include <CSFML/Graphics.h>
#include <stdio.h>
#include "snake_lib/snake.h"
#include "snake_lib/snake_game.h"
#include "snake_lib/data_manager.h"

int main() {

    PlayerData GameData;

    printf("Loading Player Data...\n");

    if(!LoadPlayerDataFromFile("PlayerData.bin" , &GameData)) {
        printf("Error occured...\n");
        return -1;
    }

    printf("Loaded player data :\t LastScore: %u\t PlayerRecord: %u\n" , GameData.PlayerLastScore , GameData.PlayerRecord);
    
    Game SnakeGame;
    
    if(Game_Init(&SnakeGame) < 0) {
        printf("an error occured during game init...\n");
        Game_FreeRessources(&SnakeGame);
        return -1;
    }

    int GameExitCode = Game_Loop(&SnakeGame);

    if(GameExitCode < 0) {
        printf("An error occured during the game...\n");
    }
    
    time_t stamp = time(NULL);
    
    struct tm* TimeInfo = localtime(&stamp);

    
    FILE* log_file = fopen("log.txt" , "a");
    
    if(log_file && TimeInfo) {
        
        char buffer[32];
        
        strftime(buffer , 32 , "%d/%m/%Y %H:%M:%S" , TimeInfo);

        fprintf(log_file , "<%s>\tSCORE\t%u\n" , buffer , SnakeGame.score);
    }

    fclose(log_file);
    
    GameData.PlayerLastScore = SnakeGame.score;
    GameData.PlayerRecord = SnakeGame.score > GameData.PlayerRecord ? SnakeGame.score : GameData.PlayerRecord;

    SavePlayerDataToFile(GameData , "PlayerData.bin");

    Game_FreeRessources(&SnakeGame);

    return 0;
}