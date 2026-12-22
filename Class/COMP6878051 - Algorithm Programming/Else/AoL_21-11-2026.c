#include <stdio.h>
#include <string.h>

int main() {
    char String1[101];
    char String2[101];

    char StringA[201];
    
    // Looping Var
    int i, j, k, l, m;
    scanf(" %100[^\n]", String1);
    scanf(" %100[^\n]", String2);  

    for (i = 0; i < 100; i++) {
        if (strcmp(String1[i], String2[i]) == 0) {
            StringA[i] = String1[i];
        }
    }

    for (i = 0; i < 100; i++) {
        printf("%c", &StringA[i]);
    }

    return 0;
}
