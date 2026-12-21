#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 105
#define MAX_LEN 105

typedef struct {
    char judul[MAX_LEN];
    char penulis[MAX_LEN];
    int pinjam;
} Buku;

int compare_buku(const void *a, const void *b) {
    const Buku *bukuA = (const Buku *)a;
    const Buku *bukuB = (const Buku *)b;

    if (bukuA->pinjam != bukuB->pinjam) {
        return bukuB->pinjam - bukuA->pinjam;
    }

    return strcmp(bukuA->judul, bukuB->judul);
}

int main() {
    FILE *fp = fopen("buku.txt", "r");
    if (fp == NULL) {
        perror("Gagal membuka buku.txt");
        return 1;
    }

    Buku daftar[MAX_BOOKS];
    int count = 0;

    while (count < MAX_BOOKS &&
           fscanf(fp, " %104[^#]#%104[^#]#%d",
                  daftar[count].judul,
                  daftar[count].penulis,
                  &daftar[count].pinjam) == 3) {
        count++;
    }

    fclose(fp);

    qsort(daftar, (size_t)count, sizeof(Buku), compare_buku);

    for (int i = 0; i < count; i++) {
        printf("%s oleh %s - %d\n",
               daftar[i].judul,
               daftar[i].penulis,
               daftar[i].pinjam);
    }

    return 0;
}