/*
 * COMP6047 - Algorithm and Programming
 * Problem: Secret Code
 *
 * Description:
 * Bibi fell into a dark hole in the Amazon forest and found codes on the wall.
 * Given a string S and Q operations consisting of pairs (L, R), reverse the 
 * substring from index L to index R (1-based index) sequentially for each pair.
 * Print the resulting string after all operations are completed.[cite: 1]
 *
 * Input:
 *   - First line: T (number of test cases).[cite: 1]
 *   - Each test case starts with Q (number of queries) and string S.[cite: 1]
 *   - Next Q lines: two integers L and R representing 1-based start and end indices to reverse.[cite: 1]
 *
 * Output:
 *   For each test case, print "Case #X: Y", where X is the testcase number (starting from 1)
 *   and Y is the transformed string.[cite: 1]
 *
 * Sample Input:
 *   2
 *   3 12345
 *   1 2
 *   2 3
 *   3 4
 *   3 992299
 *   1 6
 *   1 6
 *   3 4
 *
 * Sample Output:
 *   Case #1: 23415
 *   Case #2: 992299
 */

#include <stdio.h>

int main () {
    int CaseAmt, SwapAmt, ArrLength;
    char ArrCase[100][1000];

    scanf("%d", &CaseAmt);

    if (CaseAmt < 1 || CaseAmt > 100) {
        return 0;
    }

    int i, j, k, l;

    for (i = 0; i < CaseAmt; i++) {
        scanf("%d %s", &SwapAmt, ArrCase[i]);

        for (j = 0; j < SwapAmt; j++) {
            int Swap1, Swap2;
            
            scanf("%d %d", &Swap1, &Swap2);

            char temp;
            temp = ArrCase[i][Swap1-1];
            ArrCase[i][Swap1-1] = ArrCase[i][Swap2-1];
            ArrCase[i][Swap2-1] = temp;
        }
    }

    for (i = 0; i < CaseAmt; i++) {
        printf("Case #%d: %s\n", i+1, ArrCase[i]);
    }

    return 0;
}