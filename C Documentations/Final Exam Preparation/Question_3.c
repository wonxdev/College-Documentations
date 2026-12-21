#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA 105
#define MAX_NAME 105
#define MAX_CODE 32
#define LINE_BUF 256

typedef struct {
    char kode[MAX_CODE];
    char nama[MAX_NAME];
    int nilai;
    int kehadiran;
} Peserta;

void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

bool is_valid_code(const char *kode) {
    if (strlen(kode) != 4) {
        return false;
    }
    for (int i = 0; i < 4; i++) {
        if (!isdigit((unsigned char)kode[i])) {
            return false;
        }
    }
    return true;
}

int linear_search(const Peserta daftar[], int n, const char *target) {
    for (int i = 0; i < n; i++) {
        if (strcmp(daftar[i].kode, target) == 0) {
            return i;
        }
    }
    return -1;
}

const char *cek_status(int nilai, int kehadiran) {
    if (nilai >= 70 && kehadiran >= 80) {
        return "Layak";
    } else if (nilai < 70 && kehadiran >= 80) {
        return "Nilai belum memenuhi";
    } else if (nilai >= 70 && kehadiran < 80) {
        return "Kehadiran belum memenuhi";
    } else {
        return "Nilai dan kehadiran belum memenuhi";
    }
}

int main() {
    FILE *fp = fopen("sertifikasi.txt", "r");
    if (fp == NULL) {
        perror("Gagal membuka sertifikasi.txt");
        return 1;
    }

    char line[LINE_BUF];
    int n = 0;

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }
    n = atoi(line);

    Peserta daftar[MAX_DATA];
    for (int i = 0; i < n; i++) {
        if (fgets(line, sizeof(line), fp) == NULL) {
            break;
        }
        trim_newline(line);

        char *p1 = strchr(line, '#');
        char *p2 = (p1 != NULL) ? strchr(p1 + 1, '#') : NULL;
        char *p3 = (p2 != NULL) ? strchr(p2 + 1, '#') : NULL;

        if (p1 != NULL && p2 != NULL && p3 != NULL) {
            *p1 = '\0';
            *p2 = '\0';
            *p3 = '\0';

            strncpy(daftar[i].kode, line, MAX_CODE - 1);
            daftar[i].kode[MAX_CODE - 1] = '\0';

            strncpy(daftar[i].nama, p1 + 1, MAX_NAME - 1);
            daftar[i].nama[MAX_NAME - 1] = '\0';

            daftar[i].nilai = atoi(p2 + 1);
            daftar[i].kehadiran = atoi(p3 + 1);
        }
    }

    int q = 0;
    if (fgets(line, sizeof(line), fp) != NULL) {
        q = atoi(line);
    }

    for (int x = 1; x <= q; x++) {
        char query[MAX_CODE];
        if (fgets(line, sizeof(line), fp) == NULL) {
            break;
        }
        trim_newline(line);
        strncpy(query, line, MAX_CODE - 1);
        query[MAX_CODE - 1] = '\0';

        if (!is_valid_code(query)) {
            printf("Case #%d: Kode tidak valid\n", x);
            continue;
        }

        int idx = linear_search(daftar, n, query);
        if (idx == -1) {
            printf("Case #%d: Kode tidak ditemukan\n", x);
            continue;
        }

        printf("Case #%d: %s - %s\n",
               x,
               daftar[idx].nama,
               cek_status(daftar[idx].nilai, daftar[idx].kehadiran));
    }

    fclose(fp);
    return 0;
}