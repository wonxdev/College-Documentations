/*
 * COMP6047 - Algorithm and Programming
 * Problem: Addition
 *
 * Description:
 * Read 3 lines, each in the format "a + b =", and print the sum
 * a + b for each line.
 *
 * Input:
 *   3 lines, each: [number] + [number] =
 *   (values between -100000 and 100000)
 *
 * Output:
 *   For each line, print the result of a + b.
 *
 * Sample Input:
 *   2 + 3 =
 *   4 + 3 =
 *   3 + -1 =
 *
 * Sample Output:
 *   5
 *   7
 *   2
 */

#include <stdio.h>

int main() {
#include <stdio.h>

int main() {
    char CharA, CharB;

    scanf("%c %c", &CharA, &CharB);

    int IntA, IntB, Total;

    IntA = CharA;
    IntB = CharB;

    Total = IntA * IntB;

    printf("%d", Total);

    return 0;
}
}