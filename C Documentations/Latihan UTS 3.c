#include <stdio.h>

int main () {
    int ArrCol, ArrRow;

    scanf("%d %d", &ArrCol, &ArrRow);
    int Arr[ArrCol][ArrRow];

    for (int i = 0, i < ArrCol; i++) {
        for (int j = 0; j < ArrRow; j++) {
            scanf("%d", &Arr[i][j]);
        }
    }

    int MostColumn, MostRow;
    int TotalRow[ArrRow];
    int TotalCol[ArrCol];

    // Looking for Max Row
    for (int i = 0, i < ArrCol; i++) {
        for (int j = 0; j < ArrRow; j++) {
            TotalRow[i] += Arr[i][j];
            printf("%d: %d", i, TotalRow[i]);
        }
    }

    return 0;
}