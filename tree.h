#ifndef TREE_H
#define TREE_H

typedef struct node node;

struct node {
    double val;
    node *c;
    node *b;
};

typedef struct {
    node *frc;
} gtree;

gtree *tree_create(void);
void tree_destroy(gtree *t);
void tree_print(gtree *t);
int tree_add(gtree *t, const char *path, double val);
int tree_delete(gtree *t, const char *path);
int tree_count_nonterminal(gtree *t);

#endif
