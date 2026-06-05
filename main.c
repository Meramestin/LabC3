#include <stdio.h>
#include <string.h>

#include "tree.h"

static void print_menu(void)
{
    printf("\n");
    printf("1. Печать дерева\n");
    printf("2. Добавление узла\n");
    printf("3. Удаление узла\n");
    printf("4. Подсчёт нетерминальных вершин\n");
    printf("0. Выход\n");
}

static int read_int(const char *prompt, int *value)
{
    char line[100];

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    if (sscanf(line, "%d", value) != 1) {
        return 0;
    }

    return 1;
}

static int read_double(const char *prompt, double *value)
{
    char line[100];

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    if (sscanf(line, "%lf", value) != 1) {
        return 0;
    }

    return 1;
}

static void read_path(const char *prompt, char *path, int size)
{
    int len;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(path, size, stdin) == NULL) {
        path[0] = '\0';
        return;
    }

    len = (int)strlen(path);
    if (len > 0 && path[len - 1] == '\n') {
        path[len - 1] = '\0';
    }
}

int main(void)
{
    gtree *tree;
    int menu;
    int count;
    double val;
    char path[100];

    menu = -1;

    tree = tree_create();
    if (tree == NULL) {
        printf("Ошибка malloc\n");
        return 1;
    }

    do {
        print_menu();
        if (!read_int("Выбор: ", &menu)) {
            printf("Ошибка ввода\n");
            menu = -1;
            continue;
        }

        if (menu == 1) {
            tree_print(tree);
        } else if (menu == 2) {
            read_path("Путь: ", path, sizeof(path));
            if (!read_double("Значение: ", &val)) {
                printf("Ошибка ввода\n");
            } else if (!tree_add(tree, path, val)) {
                printf("Ошибка добавления\n");
            } else {
                printf("Узел добавлен\n");
            }
        } else if (menu == 3) {
            read_path("Путь: ", path, sizeof(path));
            if (!tree_delete(tree, path)) {
                printf("Ошибка удаления\n");
            } else {
                printf("Узел удалён\n");
            }
        } else if (menu == 4) {
            count = tree_count_nonterminal(tree);
            printf("Нетерминальных вершин: %d\n", count);
        } else if (menu == 0) {
            printf("Выход\n");
        } else {
            printf("Неверный пункт меню\n");
        }
    } while (menu != 0);

    tree_destroy(tree);

    return 0;
}
