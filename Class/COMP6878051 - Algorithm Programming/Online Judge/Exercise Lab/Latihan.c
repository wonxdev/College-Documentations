#include <stdio.h>
#include <string.h>

// int LinearSearch(int arr[], int n, int target) {
//     for (int i = 0; i < n; i++) {
//         if (arr[i] == target) {
//             return i;
//         }
//     }
//     return -1;
// }

int LinearSearchChar(char arr[][10], int n, char target[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(target, arr[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int main () {
    char arr[][10] = {"Ditus", "Lim", "Natsu"};
    int n = sizeof(arr) / sizeof(arr[0]);

    char target[] = "Ditsss";

    int HasilReturn = LinearSearchChar(arr, n, target);

    if (HasilReturn != -1) {
        printf("Ketemu di Index %d.\n", HasilReturn);
    }
    else    printf("Rk ketemu");

    return 0;
}