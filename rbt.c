#include <stdio.h>
#include <stdlib.h>
#include "rbt.h"


rbt_node nil_node;              
rbt_node *NIL = &nil_node;      
void init_nil(void)
{
    nil_node.key = 0;
    nil_node.node_color = BLACK;
    nil_node.left = &nil_node;
    nil_node.right = &nil_node;
    nil_node.parent = &nil_node;
}
const char *color_name(color c)
{
    if (c == RED)
        return "RED";
    return "BLACK";
}
void inorder(rbt_node *n)
{
    if (n == NIL)
        return;
    inorder(n->left);
    printf(" (%d)--(%s->%d) ", n->key, color_name(n->node_color), n->node_color);
    inorder(n->right);
}
void dispaly(rbt_node *root)
{
    if (root == NULL || root == NIL)
    {
        printf("Tree is empty\n");
        return;
    }
    inorder(root);
    printf("\n");
}
void left_rotate(rbt_node **root, rbt_node *x)
{
    rbt_node *y = x->right;
    x->right = y->left;
    if (y->left != NIL)
        y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}
void right_rotate(rbt_node **root, rbt_node *x)
{
    rbt_node *y = x->left;
    x->left = y->right;
    if (y->right != NIL)
        y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        *root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
}
void insert_fixup(rbt_node **root, rbt_node *z)
{
    rbt_node *uncle;
    while (z->parent->node_color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            uncle = z->parent->parent->right;
            if (uncle->node_color == RED)           
            {
                z->parent->node_color = BLACK;
                uncle->node_color = BLACK;
                z->parent->parent->node_color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)          
                {
                    z = z->parent;
                    left_rotate(root, z);
                }
                z->parent->node_color = BLACK;      
                z->parent->parent->node_color = RED;
                right_rotate(root, z->parent->parent);
            }
        }
        else                                        
        {
            uncle = z->parent->parent->left;
            if (uncle->node_color == RED)
            {
                z->parent->node_color = BLACK;
                uncle->node_color = BLACK;
                z->parent->parent->node_color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    right_rotate(root, z);
                }
                z->parent->node_color = BLACK;
                z->parent->parent->node_color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }
    (*root)->node_color = BLACK;                   
}
int insert(rbt_node **root, data_t key)
{
    rbt_node *parent = NIL;
    rbt_node *curr;
    rbt_node *new_node;
    if (*root == NULL)
    {
        init_nil();
        *root = NIL;
    }
    curr = *root;
    while (curr != NIL)
    {
        parent = curr;
        if (key == curr->key)
            return FAILURE;                        
        if (key < curr->key)
            curr = curr->left;
        else
            curr = curr->right;
    }
    new_node = malloc(sizeof(rbt_node));
    if (new_node == NULL)
        return FAILURE;
    new_node->key = key;
    new_node->node_color = RED;                    
    new_node->left = NIL;
    new_node->right = NIL;
    new_node->parent = parent;
    if (parent == NIL)
        *root = new_node;
    else if (key < parent->key)
        parent->left = new_node;
    else
        parent->right = new_node;

    if (parent == NIL)                             
    {
        new_node->node_color = BLACK;
        return SUCCESS;
    }
    printf("\nBefore Balancing Red Black Tree is :\n");
    dispaly(*root);
    insert_fixup(root, new_node);
    printf("Tree is balance\n");
    dispaly(*root);
    return SUCCESS;
}
int search(rbt_node **root, data_t key, rbt_node **found)
{
    rbt_node *curr;
    if (*root == NULL)
        return FAILURE;
    curr = *root;
    while (curr != NIL)
    {
        if (key == curr->key)
        {
            if (found != NULL)
                *found = curr;
            return SUCCESS;
        }
        if (key < curr->key)
            curr = curr->left;
        else
            curr = curr->right;
    }
    return FAILURE;
}
rbt_node *min_node(rbt_node *n)         
{
    while (n->left != NIL)
        n = n->left;
    return n;
}
rbt_node *max_node(rbt_node *n)         
{
    while (n->right != NIL)
        n = n->right;
    return n;
}
int minimum(rbt_node **root, data_t *min)
{
    if (*root == NULL)
        return FAILURE;
    *min = min_node(*root)->key;
    return SUCCESS;
}
int maximum(rbt_node **root, data_t *max)
{
    if (*root == NULL)
        return FAILURE;
    *max = max_node(*root)->key;
    return SUCCESS;
}
void transplant(rbt_node **root, rbt_node *u, rbt_node *v)
{
    if (u->parent == NIL)
        *root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    v->parent = u->parent;
}

void delete_fixup(rbt_node **root, rbt_node *x)
{
    rbt_node *w;                                    

    while (x != *root && x->node_color == BLACK)
    {
        if (x == x->parent->left)
        {
            w = x->parent->right;

            if (w->node_color == RED)              
            {
                w->node_color = BLACK;
                x->parent->node_color = RED;
                left_rotate(root, x->parent);
                w = x->parent->right;
            }

            if (w->left->node_color == BLACK && w->right->node_color == BLACK)
            {                                      
                w->node_color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right->node_color == BLACK)  
                {
                    w->left->node_color = BLACK;
                    w->node_color = RED;
                    right_rotate(root, w);
                    w = x->parent->right;
                }
                w->node_color = x->parent->node_color;   
                x->parent->node_color = BLACK;
                w->right->node_color = BLACK;
                left_rotate(root, x->parent);
                x = *root;
            }
        }
        else                                        
        {
            w = x->parent->left;

            if (w->node_color == RED)
            {
                w->node_color = BLACK;
                x->parent->node_color = RED;
                right_rotate(root, x->parent);
                w = x->parent->left;
            }

            if (w->right->node_color == BLACK && w->left->node_color == BLACK)
            {
                w->node_color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left->node_color == BLACK)
                {
                    w->right->node_color = BLACK;
                    w->node_color = RED;
                    left_rotate(root, w);
                    w = x->parent->left;
                }
                w->node_color = x->parent->node_color;
                x->parent->node_color = BLACK;
                w->left->node_color = BLACK;
                right_rotate(root, x->parent);
                x = *root;
            }
        }
    }
    x->node_color = BLACK;
}
void remove_node(rbt_node **root, rbt_node *z)
{
    rbt_node *y = z;           
    rbt_node *x;               
    color y_color = y->node_color;
    if (z->left == NIL)                            
    {
        x = z->right;
        transplant(root, z, z->right);
    }
    else if (z->right == NIL)                       
    {
        x = z->left;
        transplant(root, z, z->left);
    }
    else                                            
    {
        y = min_node(z->right);                     
        printf("successor data : %d\n", y->key);
        y_color = y->node_color;
        x = y->right;
        if (y->parent == z)
            x->parent = y;
        else
        {
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->node_color = z->node_color;
    }
    free(z);
    if (y_color == BLACK)
        delete_fixup(root, x);

    nil_node.parent = NIL;                          
    if (*root == NIL)                               
        *root = NULL;
}
int del_node(rbt_node **root, data_t key)
{
    rbt_node *z;
    if (*root == NULL)
        return FAILURE;
    if (search(root, key, &z) == FAILURE)
        return FAILURE;
    remove_node(root, z);
    return SUCCESS;
}
int del_min(rbt_node **root)
{
    if (*root == NULL)
        return FAILURE;
    remove_node(root, min_node(*root));
    return SUCCESS;
}
int del_max(rbt_node **root)
{
    if (*root == NULL)
        return FAILURE;
    remove_node(root, max_node(*root));
    return SUCCESS;
}


void free_all(rbt_node *n)
{
    if (n == NIL)
        return;
    free_all(n->left);
    free_all(n->right);
    free(n);
}

void destroy(rbt_node **root)
{
    if (*root != NULL)
        free_all(*root);
    *root = NULL;
}