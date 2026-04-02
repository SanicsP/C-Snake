#ifndef INCLUDE_DATA_MANAGER_H
#define INCLUDE_DATA_MANAGER_H

#include <inttypes.h>
#include <stdio.h>


typedef struct PlayerData_S {
    uint64_t PlayerLastScore;
    uint64_t PlayerRecord;
}PlayerData;

int LoadPlayerDataFromFile(const char* FilePath , PlayerData* Data);
void SavePlayerDataToFile(PlayerData Data , const char* FilePath);


#endif