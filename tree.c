#include <stdio.h>
#include <stdlib.h>

#include "tree.h"

static node *node_create(double val)
{
    node *tmp;

    tmp = (node *)malloc(sizeof(node));
    if (tmp == NULL) {
        return NULL;
    }

    tmp->val = val;
    tmp->c = NULL;
    tmp->b = NULL;

    return tmp;
}

static void node_destroy(node *root)
{
    if (root == NULL) {
        return;
    }

    node_destroy(root->c);
    node_destroy(root->b);
    free(root);
}

static void node_destroy_childs(node *root)
{
    if (root == NULL) {
        return;
    }

    node_destroy(root->c);
    free(root);
}

static void node_print(node *root, int level)
{
    int i;
    node *tmp;

    tmp = root;
    while (tmp != NULL) {
        for (i = 0; i < level; i++) {
            printf("  ");
        }
        printf("%.2lf\n", tmp->val);

        node_print(tmp->c, level + 1);
        tmp = tmp->b;
    }
}

static node *node_find(node *root, const char *path)
{
    int i;
    node *tmp;

    if (root == NULL || path == NULL) {
        return NULL;
    }

    tmp = root;
    for (i = 0; path[i] != '\0'; i++) {
        if (path[i] == 'c') {
            tmp = tmp->c;
        } else if (path[i] == 'b') {
            tmp = tmp->b;
        } else {
            return NULL;
        }

        if (tmp == NULL) {
            return NULL;
        }
    }

    return tmp;
}

static int node_count_nonterminal(node *root)
{
    int count;

    if (root == NULL) {
        return 0;
    }

    count = 0;
    if (root->c != NULL) {
        count = 1;
    }

    count = count + node_count_nonterminal(root->c);
    count = count + node_count_nonterminal(root->b);

    return count;
}

gtree *tree_create(void)
{
    gtree *t;

    t = (gtree *)malloc(sizeof(gtree));
    if (t == NULL) {
        return NULL;
    }

    t->frc = NULL;

    return t;
}

void tree_destroy(gtree *t)
{
    if (t == NULL) {
        return;
    }

    node_destroy(t->frc);
    free(t);
}

void tree_print(gtree *t)
{
    if (t == NULL || t->frc == NULL) {
        printf("Дерево пустое\n");
        return;
    }

    node_print(t->frc, 0);
}

int tree_add(gtree *t, const char *path, double val)
{
    node *parent;
    node *new_node;
    node *tmp;

    if (t == NULL || path == NULL) {
        return 0;
    }

    if (t->frc == NULL) {
        if (path[0] != '\0') {
            return 0;
        }

        new_node = node_create(val);
        if (new_node == NULL) {
            return 0;
        }

        t->frc = new_node;
        return 1;
    }

    parent = node_find(t->frc, path);
    if (parent == NULL) {
        return 0;
    }

    new_node = node_create(val);
    if (new_node == NULL) {
        return 0;
    }

    if (parent->c == NULL) {
        parent->c = new_node;
    } else {
        tmp = parent->c;
        while (tmp->b != NULL) {
            tmp = tmp->b;
        }
        tmp->b = new_node;
    }

    return 1;
}

int tree_delete(gtree *t, const char *path)
{
    int i;
    node *parent;
    node *del;

    if (t == NULL || path == NULL || t->frc == NULL) {
        return 0;
    }

    if (path[0] == '\0') {
        node_destroy(t->frc);
        t->frc = NULL;
        return 1;
    }

    parent = t->frc;
    for (i = 0; path[i + 1] != '\0'; i++) {
        if (path[i] == 'c') {
            parent = parent->c;
        } else if (path[i] == 'b') {
            parent = parent->b;
        } else {
            return 0;
        }

        if (parent == NULL) {
            return 0;
        }
    }

    if (path[i] == 'c') {
        del = parent->c;
        if (del == NULL) {
            return 0;
        }
        parent->c = del->b;
    } else if (path[i] == 'b') {
        del = parent->b;
        if (del == NULL) {
            return 0;
        }
        parent->b = del->b;
    } else {
        return 0;
    }

    del->b = NULL;
    node_destroy_childs(del);

    return 1;
}

int tree_count_nonterminal(gtree *t)
{
    if (t == NULL) {
        return 0;
    }

    return node_count_nonterminal(t->frc);
}
