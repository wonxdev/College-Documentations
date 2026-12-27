#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROWS 10000

struct Restaurant {
    char name[100];
    char city[50];
    int cost;
    char currency[50];
    int price_range;
    float rating;
    char rating_text[30];
    int votes;
};

struct Restaurant data[MAX_ROWS];
int total_rows = 0;

int parseCSVLine(char *line, char fields[8][100]) {
    int col = 0;
    int pos = 0;
    int in_quotes = 0;
    int i = 0;

    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r' && col < 8) {
        if (line[i] == '"') {
            in_quotes = !in_quotes;
        } else if (line[i] == ',' && !in_quotes) {
            fields[col][pos] = '\0';
            col++;
            pos = 0;
        } else {
            if (pos < 99) {
                fields[col][pos] = line[i];
                pos++;
            }
        }
        i++;
    }

    if (col < 8) {
        fields[col][pos] = '\0';
        col++;
    }

    return col;
}

void printHeader() {
    printf("%-28s %-18s %-12s %-18s %-11s %-7s %-14s %-8s\n",
           "Restaurant Name", "City", "Cost for two", "Currency",
           "Price range", "Rating", "Rating text", "Votes");
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

void printRow(struct Restaurant r) {
    printf("%-28.28s %-18.18s %-12d %-18.18s %-11d %-7.1f %-14.14s %-8d\n",
           r.name, r.city, r.cost, r.currency,
           r.price_range, r.rating, r.rating_text, r.votes);
}

int getColumnIndex(char *col_name) {
    if (strcmp(col_name, "Restaurant Name") == 0 || strcmp(col_name, "Restaurant name") == 0) {
        return 0;
    } else if (strcmp(col_name, "City") == 0) {
        return 1;
    } else if (strcmp(col_name, "Cost for two") == 0) {
        return 2;
    } else if (strcmp(col_name, "Currency") == 0) {
        return 3;
    } else if (strcmp(col_name, "Price range") == 0) {
        return 4;
    } else if (strcmp(col_name, "Rating") == 0) {
        return 5;
    } else if (strcmp(col_name, "Rating text") == 0) {
        return 6;
    } else if (strcmp(col_name, "Votes") == 0) {
        return 7;
    }
    return -1;
}

int compareRows(struct Restaurant a, struct Restaurant b, int col) {
    if (col == 0) return strcmp(a.name, b.name);
    if (col == 1) return strcmp(a.city, b.city);
    if (col == 2) return (a.cost > b.cost) - (a.cost < b.cost);
    if (col == 3) return strcmp(a.currency, b.currency);
    if (col == 4) return (a.price_range > b.price_range) - (a.price_range < b.price_range);
    if (col == 5) return (a.rating > b.rating) - (a.rating < b.rating);
    if (col == 6) return strcmp(a.rating_text, b.rating_text);
    if (col == 7) return (a.votes > b.votes) - (a.votes < b.votes);
    return 0;
}

int main() {
    int Running, Choice;
    int i, j;
    Running = 1;

    FILE *fptr = fopen("restaurant(in).csv", "r");
    if (fptr == NULL) {
        printf("ERROR: Could Not Open File.\n");
        return 1;
    }

    char line[1024];
    fgets(line, sizeof(line), fptr);

    while (total_rows < MAX_ROWS && fgets(line, sizeof(line), fptr) != NULL) {
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        char fields[8][100];
        if (parseCSVLine(line, fields) < 8) {
            continue;
        }
        strcpy(data[total_rows].name, fields[0]);
        strcpy(data[total_rows].city, fields[1]);
        data[total_rows].cost = atoi(fields[2]);
        strcpy(data[total_rows].currency, fields[3]);
        data[total_rows].price_range = atoi(fields[4]);
        data[total_rows].rating = (float)atof(fields[5]);
        strcpy(data[total_rows].rating_text, fields[6]);
        data[total_rows].votes = atoi(fields[7]);
        total_rows++;
    }
    fclose(fptr);

    while (Running) {
        printf("\nWhat do you want to do?\n");
        printf("1. Display data\n");
        printf("2. Search Data\n");
        printf("3. Sort Data\n");
        printf("4. Export Data\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        scanf("%d", &Choice);
        getchar();

        switch (Choice) {
            case 1: {
                int Rows;
                printf("Number of rows: ");
                scanf("%d", &Rows);
                getchar();

                while (Rows <= 0) {
                    printf("Invalid number. Enter a positive integer: ");
                    scanf("%d", &Rows);
                    getchar();
                }

                if (Rows > total_rows) {
                    Rows = total_rows;
                }

                printHeader();
                for (i = 0; i < Rows; i++) {
                    printRow(data[i]);
                }
                break;
            }
            case 2: {
                char col_name[50];
                char query[100];
                printf("Choose column: ");
                scanf(" %[^\n]", col_name);
                printf("What data do you want to find? ");
                scanf(" %[^\n]", query);

                int col = getColumnIndex(col_name);
                if (col == -1) {
                    printf("Invalid column name!\n");
                    break;
                }

                int found = 0;
                char num_buf[50];
                for (i = 0; i < total_rows; i++) {
                    int match = 0;
                    if (col == 0) match = (strcmp(data[i].name, query) == 0);
                    else if (col == 1) match = (strcmp(data[i].city, query) == 0);
                    else if (col == 2) {
                        sprintf(num_buf, "%d", data[i].cost);
                        match = (strcmp(num_buf, query) == 0);
                    } else if (col == 3) match = (strcmp(data[i].currency, query) == 0);
                    else if (col == 4) {
                        sprintf(num_buf, "%d", data[i].price_range);
                        match = (strcmp(num_buf, query) == 0);
                    } else if (col == 5) {
                        sprintf(num_buf, "%g", data[i].rating);
                        match = (strcmp(num_buf, query) == 0);
                    } else if (col == 6) match = (strcmp(data[i].rating_text, query) == 0);
                    else if (col == 7) {
                        sprintf(num_buf, "%d", data[i].votes);
                        match = (strcmp(num_buf, query) == 0);
                    }

                    if (match) {
                        if (!found) {
                            printHeader();
                        }
                        printRow(data[i]);
                        found = 1;
                    }
                }

                if (!found) {
                    printf("Data not found!\n");
                }
                break;
            }
            case 3: {
                char col_name[50];
                char dir[20];
                printf("Choose column: ");
                scanf(" %[^\n]", col_name);

                int col = getColumnIndex(col_name);
                if (col == -1) {
                    printf("Invalid column name!\n");
                    break;
                }

                printf("Sort ascending or descending (asc/desc)? ");
                scanf("%s", dir);
                while (strcmp(dir, "asc") != 0 && strcmp(dir, "desc") != 0) {
                    printf("Invalid direction. Enter 'asc' or 'desc': ");
                    scanf("%s", dir);
                }

                int asc = (strcmp(dir, "asc") == 0);
                for (i = 0; i < total_rows - 1; i++) {
                    int target = i;
                    for (j = i + 1; j < total_rows; j++) {
                        int cmp = compareRows(data[j], data[target], col);
                        if ((asc && cmp < 0) || (!asc && cmp > 0)) {
                            target = j;
                        }
                    }
                    if (target != i) {
                        struct Restaurant temp = data[i];
                        data[i] = data[target];
                        data[target] = temp;
                    }
                }

                int limit = (total_rows < 10) ? total_rows : 10;
                printHeader();
                for (i = 0; i < limit; i++) {
                    printRow(data[i]);
                }
                break;
            }
            case 4: {
                char filename[100];
                char out_name[110];
                printf("File name: ");
                scanf(" %[^\n]", filename);
                sprintf(out_name, "%s.csv", filename);

                FILE *out = fopen(out_name, "w");
                if (out == NULL) {
                    printf("ERROR: Could Not Write File.\n");
                    break;
                }

                fprintf(out, "Restaurant Name,City,Cost for two,Currency,Price range,Rating,Rating text,Votes\n");
                for (i = 0; i < total_rows; i++) {
                    if (strchr(data[i].name, ',') != NULL) {
                        fprintf(out, "\"%s\",", data[i].name);
                    } else {
                        fprintf(out, "%s,", data[i].name);
                    }
                    fprintf(out, "%s,%d,%s,%d,%g,%s,%d\n",
                            data[i].city,
                            data[i].cost,
                            data[i].currency,
                            data[i].price_range,
                            data[i].rating,
                            data[i].rating_text,
                            data[i].votes);
                }
                fclose(out);
                printf("Data successfully written to file %s!\n", out_name);
                break;
            }
            case 5:
                printf("Closing Program.\n");
                Running = 0;
                break;
            default:
                printf("Invalid Choice.\n");
        }
    }

    printf("Program Closed Safely.\n");
    return 0;
}
