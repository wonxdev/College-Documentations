#include <stdio.h>
#include <string.h>

int main () {
    int TestCase;
    char Array[100][1000];

    scanf("%d", &TestCase);

    int i, j, k, l;
    for (i = 0; i < TestCase; i++) {
        scanf(" %999[^\n]", Array[i]);
    }

    for (i = 0; i < TestCase; i++) {
        int left = 0;
        int right = strlen(Array[i]) - 1;
        
        char temp;
        
        while (left < right) {
            temp = Array[i][left];
            Array[i][left] = Array[i][right];
            Array[i][right] = temp;

            left++;
            right--;
        }
    }

    for (i = 0; i < TestCase; i++) {
        printf("Case #%d: %s\n", i+1, Array[i]);
    }
    return 0;
}