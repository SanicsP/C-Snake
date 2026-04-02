#include "data_manager.h"

int LoadPlayerDataFromFile(const char* FilePath , PlayerData* Data) {
    
    FILE* InputFile = fopen(FilePath , "rb");

    if(!InputFile){
        printf("[Data Reading] Couldn't read the file %s \n" , FilePath);
        fclose(InputFile);
        return -1;
    }

    PlayerData InputData;

    if(!fread(&InputData , sizeof(PlayerData) , 1 , InputFile)) {
        printf("[Data Reading] An error occured while reading the file '%s' \n" , FilePath);
        fclose(InputFile);
        return -1;
    } 

    Data->PlayerLastScore = InputData.PlayerLastScore;
    Data->PlayerRecord = InputData.PlayerRecord;
    
    fclose(InputFile);
    
    return 1;
}

void SavePlayerDataToFile(PlayerData Data , const char* FilePath) {
    FILE* OutputFile = fopen(FilePath , "wb");

    if(!OutputFile){
        printf("[Data Saving] couldn't open the file %s \n" , FilePath);
        fclose(OutputFile);
        return ;
    }

    if(!fwrite(&Data , sizeof(PlayerData) , 1 , OutputFile)) {
        printf("[Data Saving] Couldn't save data to the file %s \n" , FilePath);
        fclose(OutputFile);
        return ;
    }


}