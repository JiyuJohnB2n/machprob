#include <stdio.h>

void UsernameInp(void){
    FILE *saveFile = fopen("saveFile.txt", "r");
    char sFBuffer[255];
    if (saveFile != NULL)
    {
        while(fgets(sFBuffer, 255, saveFile) != NULL){
        }
        fclose(saveFile);
    }
}
