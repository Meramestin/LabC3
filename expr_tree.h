#ifndef EXPR_TREE_H
#define EXPR_TREE_H

typedef struct node node;

struct node {
    char val;
    node *l;
    node *r;
};

typedef node *tree;

tree cr_empty(void);
int is_empty(tree tr);
tree build(char val, tree l, tree r);
void destroy_tree(tree tr);
void print_tree(tree tr, int depth);
void print_expr(tree tr);
tree transform(tree tr);

int infix2postfix(const char *infix, char *postfix, int size);
int postfix2tree(const char *postfix, tree *tr);
void process_expr(const char *expr);

#endif
