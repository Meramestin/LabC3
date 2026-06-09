#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "expr_tree.h"

static int is_operand(char ch)
{
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }

    return 0;
}

static int is_operator(char ch)
{
    if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
        return 1;
    }

    return 0;
}

static int priority(char ch)
{
    if (ch == '~') {
        return 4;
    }
    if (ch == '^') {
        return 3;
    }
    if (ch == '*' || ch == '/') {
        return 2;
    }
    if (ch == '+' || ch == '-') {
        return 1;
    }

    return 0;
}

static int right_assoc(char ch)
{
    if (ch == '^' || ch == '~') {
        return 1;
    }

    return 0;
}

static void print_expr_rec(tree tr)
{
    if (tr == NULL) {
        return;
    }

    if (tr->val == '~') {
        printf("(-");
        print_expr_rec(tr->r);
        printf(")");
    } else if (is_operator(tr->val)) {
        printf("(");
        print_expr_rec(tr->l);
        printf("%c", tr->val);
        print_expr_rec(tr->r);
        printf(")");
    } else {
        printf("%c", tr->val);
    }
}

tree cr_empty(void)
{
    return NULL;
}

int is_empty(tree tr)
{
    if (tr == NULL) {
        return 1;
    }

    return 0;
}

tree build(char val, tree l, tree r)
{
    tree tmp;

    tmp = (tree)malloc(sizeof(node));
    if (tmp == NULL) {
        return NULL;
    }

    tmp->val = val;
    tmp->l = l;
    tmp->r = r;

    return tmp;
}

void destroy_tree(tree tr)
{
    if (tr == NULL) {
        return;
    }

    destroy_tree(tr->l);
    destroy_tree(tr->r);
    free(tr);
}

void print_tree(tree tr, int depth)
{
    int i;

    if (tr == NULL) {
        return;
    }

    for (i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("%c\n", tr->val);

    print_tree(tr->l, depth + 1);
    print_tree(tr->r, depth + 1);
}

void print_expr(tree tr)
{
    if (tr == NULL) {
        printf("Дерево пустое\n");
        return;
    }

    print_expr_rec(tr);
    printf("\n");
}

tree transform(tree tr)
{
    tree pow_node;
    tree base;
    tree exponent;
    tree neg;
    tree new_pow;

    if (tr == NULL) {
        return NULL;
    }

    tr->l = transform(tr->l);
    tr->r = transform(tr->r);

    if (tr->val == '/' && tr->r != NULL && tr->r->val == '^') {
        pow_node = tr->r;
        base = pow_node->l;
        exponent = pow_node->r;

        neg = build('~', NULL, exponent);
        if (neg == NULL) {
            printf("Ошибка malloc при преобразовании\n");
            return tr;
        }

        new_pow = build('^', base, neg);
        if (new_pow == NULL) {
            printf("Ошибка malloc при преобразовании\n");
            neg->r = NULL;
            free(neg);
            return tr;
        }

        pow_node->l = NULL;
        pow_node->r = NULL;
        free(pow_node);

        tr->val = '*';
        tr->r = new_pow;
    }

    return tr;
}

int infix2postfix(const char *infix, char *postfix, int size)
{
    char stack[200];
    int top;
    int out;
    int i;
    int has_expr;
    int expect_operand;
    char ch;

    if (infix == NULL || postfix == NULL || size <= 0) {
        printf("Ошибка: NULL\n");
        return 0;
    }

    top = -1;
    out = 0;
    has_expr = 0;
    expect_operand = 1;

    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];

        if (ch == ' ' || ch == '\t' || ch == '\n') {
            continue;
        }

        has_expr = 1;

        if (is_operand(ch)) {
            if (!expect_operand) {
                printf("Ошибка: оператор стоит не там\n");
                return 0;
            }
            if (out >= size - 1) {
                printf("Ошибка: слишком длинное выражение\n");
                return 0;
            }
            postfix[out++] = ch;
            expect_operand = 0;
        } else if (ch == '(') {
            if (!expect_operand) {
                printf("Ошибка: оператор стоит не там\n");
                return 0;
            }
            if (top >= 199) {
                printf("Ошибка: слишком длинное выражение\n");
                return 0;
            }
            stack[++top] = ch;
            expect_operand = 1;
        } else if (ch == ')') {
            if (expect_operand) {
                printf("Ошибка: оператор стоит не там\n");
                return 0;
            }
            while (top >= 0 && stack[top] != '(') {
                if (out >= size - 1) {
                    printf("Ошибка: слишком длинное выражение\n");
                    return 0;
                }
                postfix[out++] = stack[top--];
            }
            if (top < 0) {
                printf("Ошибка: лишняя закрывающая скобка\n");
                return 0;
            }
            top--;
            expect_operand = 0;
        } else if (is_operator(ch)) {
            if (ch == '-' && expect_operand) {
                ch = '~';
            } else if (expect_operand) {
                printf("Ошибка: оператор стоит не там\n");
                return 0;
            }

            while (top >= 0 && stack[top] != '(' &&
                   (priority(stack[top]) > priority(ch) ||
                    (priority(stack[top]) == priority(ch) && !right_assoc(ch)))) {
                if (out >= size - 1) {
                    printf("Ошибка: слишком длинное выражение\n");
                    return 0;
                }
                postfix[out++] = stack[top--];
            }

            if (top >= 199) {
                printf("Ошибка: слишком длинное выражение\n");
                return 0;
            }
            stack[++top] = ch;
            expect_operand = 1;
        } else {
            printf("Ошибка: неизвестный символ '%c'\n", ch);
            return 0;
        }
    }

    if (!has_expr) {
        printf("Ошибка: пустое выражение\n");
        return 0;
    }

    if (expect_operand) {
        printf("Ошибка: оператор стоит не там\n");
        return 0;
    }

    while (top >= 0) {
        if (stack[top] == '(') {
            printf("Ошибка: не хватает закрывающей скобки\n");
            return 0;
        }
        if (out >= size - 1) {
            printf("Ошибка: слишком длинное выражение\n");
            return 0;
        }
        postfix[out++] = stack[top--];
    }

    postfix[out] = '\0';
    return 1;
}

int postfix2tree(const char *postfix, tree *tr)
{
    tree stack[200];
    tree left;
    tree right;
    tree tmp;
    int top;
    int i;
    int j;
    char ch;

    if (postfix == NULL || tr == NULL) {
        printf("Ошибка: NULL\n");
        return 0;
    }

    top = -1;
    *tr = NULL;

    for (i = 0; postfix[i] != '\0'; i++) {
        ch = postfix[i];

        if (is_operand(ch)) {
            tmp = build(ch, NULL, NULL);
            if (tmp == NULL) {
                printf("Ошибка malloc\n");
                for (j = 0; j <= top; j++) {
                    destroy_tree(stack[j]);
                }
                return 0;
            }
            stack[++top] = tmp;
        } else if (ch == '~') {
            if (top < 0) {
                printf("Ошибка: не хватает операндов для оператора\n");
                return 0;
            }
            right = stack[top--];
            tmp = build('~', NULL, right);
            if (tmp == NULL) {
                printf("Ошибка malloc\n");
                destroy_tree(right);
                for (j = 0; j <= top; j++) {
                    destroy_tree(stack[j]);
                }
                return 0;
            }
            stack[++top] = tmp;
        } else if (is_operator(ch)) {
            if (top < 1) {
                printf("Ошибка: не хватает операндов для оператора\n");
                for (j = 0; j <= top; j++) {
                    destroy_tree(stack[j]);
                }
                return 0;
            }
            right = stack[top--];
            left = stack[top--];
            tmp = build(ch, left, right);
            if (tmp == NULL) {
                printf("Ошибка malloc\n");
                destroy_tree(left);
                destroy_tree(right);
                for (j = 0; j <= top; j++) {
                    destroy_tree(stack[j]);
                }
                return 0;
            }
            stack[++top] = tmp;
        } else {
            printf("Ошибка: неизвестный символ '%c'\n", ch);
            for (j = 0; j <= top; j++) {
                destroy_tree(stack[j]);
            }
            return 0;
        }
    }

    if (top < 0) {
        printf("Ошибка: пустое выражение\n");
        return 0;
    }

    if (top > 0) {
        printf("Ошибка: после построения дерева в стеке осталось больше одного элемента\n");
        for (j = 0; j <= top; j++) {
            destroy_tree(stack[j]);
        }
        return 0;
    }

    *tr = stack[top];
    return 1;
}

void process_expr(const char *expr)
{
    char postfix[200];
    tree tr;

    tr = cr_empty();

    printf("Исходное выражение: %s\n", expr);

    if (!infix2postfix(expr, postfix, sizeof(postfix))) {
        printf("\n");
        return;
    }

    printf("Постфиксная запись: %s\n", postfix);

    if (!postfix2tree(postfix, &tr)) {
        printf("\n");
        return;
    }

    printf("Дерево до преобразования:\n");
    print_tree(tr, 0);

    printf("Выражение до преобразования: ");
    print_expr(tr);

    tr = transform(tr);

    printf("Дерево после преобразования:\n");
    print_tree(tr, 0);

    printf("Выражение после преобразования: ");
    print_expr(tr);
    printf("\n");

    destroy_tree(tr);
}
