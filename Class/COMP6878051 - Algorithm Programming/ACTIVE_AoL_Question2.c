#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Restaurant {
    char name[30];
    char city[30];
    int cost;
    char currency[30];
    int price_range;
    float rating;
    char rating_text[20];
    int votes;
}

int main() {
    int Running, Choice;
    int i, j, k, l;
    Running = 1;

    // Read File
    FILE *fptr = fopen("restaurant(in).csv", "r");

    if (fptr == NULL) {
        printf("ERROR: Could Not Open File.\n");
        return 1;
    }


    // Menu
    while(Running) {
        printf("What do you want to do?\n");
        printf("
            1. Display Data\n
            2. Search Data\n
            3. Sort Data\n
            4. Export Data\n
            5. Exit\n");
        scanf("%d", &Choice);
        printf("Your Choice: %d", Choice);

        switch (Choice) {
            case 1:
                int Rows;
                scanf("Number of Rows: %d", &Rows);

                for (i = 0; i < Rows; i++) {
                    fscanf("")
                }


                
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                printf("Closing Program.\n");
                Running = 0;
                break;
            default:
                printf("Invalid Choice.\n");
        }
    }

    printf("Program Closed Safely.\n");
    return 0;
}