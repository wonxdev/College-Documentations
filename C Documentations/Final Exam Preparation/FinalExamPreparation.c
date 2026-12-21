#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
   COMP6047 ALGORITHM & PROGRAMMING — MASTER C CHEATSHEET
   Topics:
     1. Struct (definition, ., ->, swapping full structs, comparators)
     2. File I/O (fopen modes, NULL check, fscanf, fgets, fprintf, fseek, fclose)
     3. Search (Linear Search, Binary Search on numbers/structs/formulas)
     4. Sorting (Bubble Sort with temp swap, Merge Sort O(n log n))
     5. Common BINUS OJ Traps & Ready-to-Adapt Templates
   ============================================================================ */

/* ----------------------------------------------------------------------------
   1. STRUCT & COMPARATORS
   Why use struct?
     Instead of separate arrays (names[], scores[], ids[]) that can get out of
     sync when sorted, a struct keeps related fields together as one record.
     - Access member of a struct variable: rec.score
     - Access member via struct pointer:    ptr->score
   ---------------------------------------------------------------------------- */
typedef struct {
    char name[105];
    long long score;
    int id;
} Record;

/* Swap two entire Record structs using a temp variable so fields stay paired */
static void swapRecord(Record *a, Record *b) {
    Record temp = *a;
    *a = *b;
    *b = temp;
}

/* Comparator convention (like qsort):
     < 0  => a comes BEFORE b
       0  => a and b are tied on primary/secondary keys
     > 0  => a comes AFTER b (so they are out of desired order)
   Below: ascending by score; if scores tie, ascending alphabetically by name. */
static int cmpRecordAscScoreThenName(const Record *a, const Record *b) {
    if (a->score != b->score) {
        return (a->score < b->score) ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

/* Descending by score; if scores tie, ascending alphabetically by name */
static int cmpRecordDescScoreThenName(const Record *a, const Record *b) {
    if (a->score != b->score) {
        return (a->score > b->score) ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

/* ----------------------------------------------------------------------------
   2. FILE HANDLING (OPEN, CHECK, READ, WRITE, SEEK, CLOSE)
   Common fopen() modes:
     "r"   -> Read existing file (fails and returns NULL if missing)
     "w"   -> Write new file or OVERWRITE existing file from scratch
     "a"   -> Append to end of file (creates file if missing)
     "r+"  -> Read/update existing file (must exist)
     "rb" / "wb" -> Binary read/write (important on Windows/MinGW for raw bytes)
   Golden rules:
     1. Always check: if (fp == NULL) { ... }
     2. Always close: fclose(fp);
     3. Watch out for leftover '\n' after fscanf/scanf before calling fgets!
   ---------------------------------------------------------------------------- */

/* Remove trailing '\n' and '\r' (Windows CRLF) from strings read by fgets */
static void stripNewline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Safe line reader from any FILE* (use stdin for standard input, or file fp) */
static int readLineSafe(FILE *fp, char *buf, size_t size) {
    if (fgets(buf, (int)size, fp) == NULL) {
        buf[0] = '\0';
        return 0; /* EOF or error */
    }
    stripNewline(buf);
    return 1;
}

/* Example: Read from an input file (e.g., testdata.in) and write to output file */
static void exampleFileReadWrite(const char *inName, const char *outName) {
    FILE *in = fopen(inName, "r");
    if (in == NULL) {
        perror("Failed to open input file");
        return;
    }

    int n;
    if (fscanf(in, "%d", &n) != 1) {
        fclose(in);
        return;
    }

    long long total = 0, x;
    for (int i = 0; i < n; i++) {
        if (fscanf(in, "%lld", &x) == 1) {
            total += x;
        }
    }

    /* Optional random access example: rewind to start of file if needed */
    rewind(in); /* same as fseek(in, 0L, SEEK_SET); */
    fclose(in);

    FILE *out = fopen(outName, "w");
    if (out == NULL) {
        perror("Failed to open output file");
        return;
    }

    fprintf(out, "Total: %lld\n", total);
    fclose(out);
}

/* ----------------------------------------------------------------------------
   3. SEARCH ALGORITHMS (LINEAR SEARCH & BINARY SEARCH)
   ---------------------------------------------------------------------------- */

/* LINEAR SEARCH:
     - Checks index 0, 1, 2, ..., n - 1 one by one.
     - Works on UNSORTED or SORTED data.
     - Time: O(n), Space: O(1).
     - Returns 0-based index if found, or -1 if not found. */
static int linearSearchLL(const long long arr[], int n, long long target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

/* BINARY SEARCH (on ASCENDING sorted long long array):
     - Repeatedly halves [lo, hi] using mid = lo + (hi - lo) / 2.
     - REQUIRES sorted array!
     - Time: O(log n), Space: O(1).
     - Returns 0-based index if found, or -1 if not found. */
static int binarySearchLL(const long long arr[], int n, long long target) {
    int lo = 0;
    int hi = n - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2; /* avoids (lo + hi) overflow */
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            lo = mid + 1; /* target is in right (larger) half */
        } else {
            hi = mid - 1; /* target is in left (smaller) half */
        }
    }
    return -1;
}

/* BINARY SEARCH on Record array sorted ASCENDING by name (A-Z) */
static int binarySearchByName(const Record arr[], int n, const char *targetName) {
    int lo = 0;
    int hi = n - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int cmp = strcmp(arr[mid].name, targetName);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

/* ----------------------------------------------------------------------------
   4. SORTING ALGORITHMS (BUBBLE SORT & MERGE SORT)
   ---------------------------------------------------------------------------- */

/* BUBBLE SORT (on long long array, ascending):
     - Outer loop i: number of passes (0 to n - 2).
     - Inner loop j: compares neighbor arr[j] and arr[j + 1] (0 to n - 2 - i).
     - Swaps using a temp variable whenever arr[j] > arr[j + 1].
     - 'swapped' flag stops early if already sorted -> O(n) best case, O(n^2) worst. */
static void bubbleSortLL(long long arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                long long temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/* BUBBLE SORT on Record structs using comparator */
static void bubbleSortRecords(Record arr[], int n,
                              int (*cmp)(const Record *, const Record *)) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp(&arr[j], &arr[j + 1]) > 0) {
                swapRecord(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/* MERGE SORT (on Record structs using comparator):
     - Divide & conquer: split [lo, hi] at mid, sort left & right, merge sorted halves.
     - Time: ALWAYS O(n log n) (fast even when N = 100,000!).
     - Space: O(n) temporary buffer.
     - Stable: uses <= so equal elements keep their relative order. */
static void mergeRecords(Record arr[], Record tmp[], int lo, int mid, int hi,
                         int (*cmp)(const Record *, const Record *)) {
    int i = lo;       /* pointer for left half [lo..mid] */
    int j = mid + 1;  /* pointer for right half [mid+1..hi] */
    int k = lo;       /* pointer for tmp[lo..hi] */

    while (i <= mid && j <= hi) {
        if (cmp(&arr[i], &arr[j]) <= 0) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        tmp[k++] = arr[i++];
    }
    while (j <= hi) {
        tmp[k++] = arr[j++];
    }

    for (int idx = lo; idx <= hi; idx++) {
        arr[idx] = tmp[idx];
    }
}

static void mergeSortRec(Record arr[], Record tmp[], int lo, int hi,
                         int (*cmp)(const Record *, const Record *)) {
    if (lo >= hi) {
        return; /* base case: 0 or 1 element is already sorted */
    }
    int mid = lo + (hi - lo) / 2;
    mergeSortRec(arr, tmp, lo, mid, cmp);
    mergeSortRec(arr, tmp, mid + 1, hi, cmp);
    mergeRecords(arr, tmp, lo, mid, hi, cmp);
}

static void mergeSortRecords(Record arr[], int n,
                             int (*cmp)(const Record *, const Record *)) {
    if (n <= 1) return;
    Record *tmp = (Record *)malloc((size_t)n * sizeof(Record));
    if (tmp == NULL) return;
    mergeSortRec(arr, tmp, 0, n - 1, cmp);
    free(tmp);
}

/* ----------------------------------------------------------------------------
   5. EXTRA OJ HELPER (OVERFLOW-SAFE SUM OF SQUARES 1^2 + ... + k^2)
   Divides by 2 and 3 before multiplying all three factors so M up to 10^18
   never overflows 64-bit unsigned long long.
   ---------------------------------------------------------------------------- */
static unsigned long long sumOfSquaresSafe(unsigned long long k) {
    unsigned long long a = k;
    unsigned long long b = k + 1;
    unsigned long long c = 2 * k + 1;

    if (a % 2ULL == 0ULL) {
        a /= 2ULL;
    } else {
        b /= 2ULL;
    }

    if (a % 3ULL == 0ULL) {
        a /= 3ULL;
    } else if (b % 3ULL == 0ULL) {
        b /= 3ULL;
    } else {
        c /= 3ULL;
    }

    return a * b * c;
}

int main(void) {
    /* Keep unused helper references out of compiler warnings during prep */
    (void)cmpRecordAscScoreThenName;
    (void)cmpRecordDescScoreThenName;
    (void)readLineSafe;
    (void)exampleFileReadWrite;
    (void)linearSearchLL;
    (void)binarySearchLL;
    (void)binarySearchByName;
    (void)bubbleSortLL;
    (void)bubbleSortRecords;
    (void)mergeSortRecords;
    (void)sumOfSquaresSafe;

    /* Put your problem-specific code here */
    return 0;
}