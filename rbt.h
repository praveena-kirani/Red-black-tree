#ifndef RBT_H
#define RBT_H

#define SUCCESS 0
#define FAILURE -1

typedef enum { RED = 0, BLACK = 1 } color;
typedef struct rbt_node {
    int key;
    color node_color;
    struct rbt_node *left;
    struct rbt_node *right;
    struct rbt_node *parent;
} rbt_node;

typedef int data_t;

int insert(rbt_node **root, data_t key);
int del_node(rbt_node **root, data_t key);
int search(rbt_node **root, data_t key, rbt_node **found);
int minimum(rbt_node **root, data_t *min);
int maximum(rbt_node **root, data_t *max);
int del_min(rbt_node **root);
int del_max(rbt_node **root);

void dispaly(rbt_node *root);
void destroy(rbt_node **root);
const char *color_name(color c);

#endif // RBT_H