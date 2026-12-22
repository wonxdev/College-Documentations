#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main () {
    char Arr1[101];
    char Arr2[101];
    
    char Prefix[101];
    char Suffix[101];
    char ArrCombination[202];

    int i;

    // Input Array 1, Array 2
    scanf("%100s", Arr1);
    scanf("%100s", Arr2);

    // Simpan Length String1 String2
    int ShortLen;
    if (strlen(Arr1) < strlen(Arr2))  ShortLen = StrLen1;   
    else                              ShortLen = StrLen2;

    // Pisah Suffix, Infix, Prefix
    int PrefixDiff = 0;
    int SuffixDiff = 0;
        // 0 = Same, 1 = Different
    int CounterPrefix = 0;
    int CounterSuffix = 0;

    /*
    Sama Dari Kiri ke Kanan = Prefix
    Beda = Infix
    Sama Dari Kanan ke Kiri = Suffix
    */
    
    for (i = 0; i < ShortLen; i++) {
        // Prefix
        if (Arr1[i] == Arr2[i] && PrefixDiff == 0) {
            Prefix[i] = Arr1[i];
            CounterPrefix++;
        }
        else    PrefixDiff = 1;
        
        // Suffix
        if (Arr1[StrLen1 - 1 - i] == Arr2[StrLen2 - 1 - i] && SuffixDiff == 0) {
            Suffix[i] = Arr1[StrLen1 - 1 - i];
            CounterSuffix++;
        }
        else    SuffixDiff = 1;
    }

    Prefix[CounterPrefix] = '\0';
    Suffix[CounterSuffix] = '\0';

    // Prefix Suffix Length
    int PrefixLen = strlen(Prefix);
    int SuffixLen = strlen(Suffix);
    int CombineLen = PrefixLen + SuffixLen;

    // Combine Prefix and Suffix
    for (i = 0; i < PrefixLen; i++) {
        ArrCombination[i] = Prefix[i];   
    }

    for (i = 0; i < SuffixLen; i++) {
        ArrCombination[CombineLen - 1 - i] = Suffix[i];
    }
    ArrCombination[CombineLen] = '\0';


    // Inverse
    for (i = 0; i < CombineLen; i++) {
        if (islower(ArrCombination[i]))     ArrCombination[i] = toupper(ArrCombination[i]);
        else                                ArrCombination[i] = tolower(ArrCombination[i]);
    }

    // Print
    if (CombineLen != 0) {
        printf("%s\n", ArrCombination);
    }
    else    printf("No Output\n");
    
    return 0;
}

/*
Urutan Logika
    - Prefix = Sebelum beda
    - Suffix = Setelah beda
- Kalau sama semua = Prefix = Suffix
- Gabungin Prefix sama Suffix
- Inverse Gabungan
*/