#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(){
    
    char pass[101];
    scanf("%s", &pass);

    if (strlen(pass) < 10){
        printf("Invalid");
        return 0;
    }

    int jumlahkapital = 0;
    for (int i = 0; i < strlen(pass); i++){
        if (isupper(pass[i])){
            jumlahkapital++;
        }
        if (jumlahkapital == 0){
            printf("Invalid");
            return 0;
        }
    }

    int hurufkecil = 0;
    for (int i = 0; i < strlen(pass); i++){
        if (islower(pass[i])){
            hurufkecil++;
        }
        if (hurufkecil == 0){b
            printf("Invalid");
            return 0;
        }
    }

    int digitangka = 0;
    for (int i = 0; i < strlen(pass); i++){
        if (isdigit(pass[i])){
            digitangka++;
        }
        if (digitangka == 0){
            printf("Invalid");
            return 0;
        }
    }

    int karakterkhusus = 0;
    for (int i = 0; i < strlen(pass); i++){
        if (!isalnum(pass[i])){
            karakterangka++;
        }
        if (!isalnum == 0){
            printf("Invalid");
            return 0;
        }
    }

    printf("Valid")


    return 0;
}