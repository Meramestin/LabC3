#include <stdio.h>
#include <string.h>

#include "expr_tree.h"

int main(void)
{
    FILE *fin;
    char line[200];
    int len;
    int num;

    fin = fopen("input.txt", "r");
    if (fin == NULL) {
        printf("Ошибка: не удалось открыть input.txt\n");
        return 1;
    }

    num = 1;
    while (fgets(line, sizeof(line), fin) != NULL) {
        len = (int)strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        printf("===== Выражение %d =====\n", num);
        process_expr(line);
        num++;
    }

    fclose(fin);
    return 0;
}
