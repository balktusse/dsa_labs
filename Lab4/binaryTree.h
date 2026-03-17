#ifndef BST_H
#define BST_H

// Definition of the Node structure
typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
} Node;

// Function declarations
Node *createNode(int key);
Node *insert(Node *root, int key);
Node *search(Node *root, int key);
void transplant(Node *root, Node *u, Node *v);
Node *deleteNode(Node *root, Node *z);
int depth(Node *node);
int size(Node *node);
void inorderTreeWalk(Node *root);
Node *treeMinimum(Node *node);
Node *treeMaximum(Node *node);
Node *successor(Node *node);
Node *predecessor(Node *node);
void freeTree(Node **root);

#endif