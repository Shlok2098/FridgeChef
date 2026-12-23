#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Recipe {
    char name[30];
    char ing[15][30];
    int count, time, veg, matched;
    float pct;
};

char pantry[50][30];
int n = 0;

int has(char *item)
{
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(item, pantry[i]) == 0)
            return 1;
    return 0;
}

void save()
{
    int i;
    FILE *fp = fopen("pantry.txt", "w");
    for (i = 0; i < n; i++)
        fprintf(fp, "%s\n", pantry[i]);
    fclose(fp);
}

void show(struct Recipe *r, int total, int vegOnly)
{
    int i, j;
    struct Recipe t;

    for (i = 0; i < total; i++) {
        r[i].matched = 0;
        for (j = 0; j < r[i].count; j++)
            r[i].matched += has(r[i].ing[j]);
        r[i].pct = r[i].matched * 100.0 / r[i].count;
    }

    for (i = 0; i < total - 1; i++)
        for (j = 0; j < total - 1 - i; j++)
            if (r[j].pct < r[j + 1].pct) {
                t = r[j];
                r[j] = r[j + 1];
                r[j + 1] = t;
            }

    for (i = 0; i < total; i++) {
        if (r[i].matched == 0 || (vegOnly && !r[i].veg))
            continue;
        for (j = 0; r[i].name[j] != '\0'; j++)
            printf("%c", r[i].name[j] == '_' ? ' ' : r[i].name[j]);
        printf(" (%.0f%%) | %d min | ", r[i].pct, r[i].time);
        printf("%s", r[i].veg ? "Veg" : "Non-veg");
        if (r[i].matched < r[i].count) {
            printf(" | missing:");
            for (j = 0; j < r[i].count; j++)
                if (!has(r[i].ing[j]))
                    printf(" %s", r[i].ing[j]);
        }
        printf("\n");
    }
}

int main()
{
    struct Recipe *r = malloc(50 * sizeof(struct Recipe));
    char choice, item[30];
    int total = 0, k, i;
    FILE *fp = fopen("recipes.txt", "r");

    if (fp == NULL) {
        printf("recipes.txt not found\n");
        return 1;
    }
    while (total < 50 && fscanf(fp, "%s %d %d %d", r[total].name,
                  &r[total].time, &r[total].veg, &r[total].count) == 4) {
        for (i = 0; i < r[total].count; i++)
            fscanf(fp, "%s", r[total].ing[i]);
        total++;
    }
    fclose(fp);

    fp = fopen("pantry.txt", "r");
    if (fp != NULL) {
        while (n < 50 && fscanf(fp, "%s", pantry[n]) == 1)
            n++;
        fclose(fp);
    }

    do {
        printf("\n1. Add ingredients\n2. View pantry\n3. Find recipes\n");
        printf("4. Veg recipes only\n5. Save and exit\n6. Clear pantry\n");
        printf("Choice: ");
        scanf(" %c", &choice);
        if (choice == '1') {
            printf("How many? ");
            scanf("%d", &k);
            for (i = 0; i < k && n < 50; i++) {
                scanf("%s", item);
                if (!has(item))
                    strcpy(pantry[n++], item);
            }
            save();
        } else if (choice == '2') {
            for (i = 0; i < n; i++)
                printf("%s\n", pantry[i]);
        } else if (choice == '3' || choice == '4') {
            show(r, total, choice == '4');
        } else if (choice == '6') {
            n = 0;
            save();
            printf("Pantry cleared.\n");
        }
    } while (choice != '5');

    save();
    free(r);
    return 0;
}
