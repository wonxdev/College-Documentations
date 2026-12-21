#include <stdio.h>

typedef struct {
    char Nama[];
    int Nilai[];
} StudentData;

int main() {
    FILE *fp = fopen("notes.txt", "w");

    if (fp == NULL) {
        perror("Error Opening File");
        return 1;
    }

    fprintf(fp, "Score: %d\n", 95);

    fclose(fp);

    fp = fopen("notes.txt", "r");
    
    
    int i = 0;

    while (!feof(fp)) {
        fscanf("%[^;]; %d", &StudentData[i])
    }


    return 0;
}