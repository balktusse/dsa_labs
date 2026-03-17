#include <stdio.h>
#include <stdlib.h>
#include "binaryTree.h"

// Create a new node
Node *createNode(int key) {
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL)
    {
        perror("Memory allocation failed\n");
        return NULL;
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;
    return newNode;
}

// Insert a node into the binary tree
Node *insert(Node *root, int key) {
    if (root == NULL) {
        return createNode(key);
    } else {
        Node *cursor = root;
        Node *parent = NULL;
        while (cursor != NULL) {
            parent = cursor;
            if (key < cursor->key) {
                cursor = cursor->left;
            } else {
                cursor = cursor->right;
            }
        }
        Node *newNode = createNode(key);
        if (key < parent->key) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        newNode->parent = parent;
        return root;
    }
}

// Search for a node with a given key
Node *search(Node *root, int key) {
    while (root != NULL && key != root->key) {
        if (key < root->key) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return root;
}

// Helper function to transplant nodes
void transplant(Node *root, Node *old, Node *new) {
    if (old->parent == NULL) {
        root = new;
    } else if (old == old->parent->left) {
        old->parent->left = new;
    } else {
        old->parent->right = new;
    }
    if (new != NULL) {
        new->parent = old->parent;
    }
}

// Delete a node from the binary tree
Node *deleteNode(Node *root, Node *victim) {
    if (victim->left == NULL) {
        transplant(root, victim, victim->right);
    } else if (victim->right == NULL) {
        transplant(root, victim, victim->left);
    } else {
        Node *y = treeMinimum(victim->right);
        if (y->parent != victim) {
            transplant(root, y, y->right);
            y->right = victim->right;
            y->right->parent = y;
        }
        transplant(root, victim, y);
        y->left = victim->left;
        y->left->parent = y;
    }
    free(victim);
    return root;
}

// Compute the depth of the tree
int depth(Node *node) {
    if (node == NULL) {
        return 0;
    } else {
        int leftDepth = depth(node->left);
        int rightDepth = depth(node->right);
        if (leftDepth > rightDepth) {
            return leftDepth + 1;
        } else {
            return rightDepth + 1;
        }
    }
}

// Compute the size of the tree (number of nodes)
int size(Node *node) {
    if (node == NULL) {
        return 0;
    } else {
        return size(node->left) + 1 + size(node->right);
    }
}

// Inorder tree walk
void inorderTreeWalk(Node *root) {
    if (root != NULL) {
        inorderTreeWalk(root->left);
        printf("%d ", root->key);
        inorderTreeWalk(root->right);
    }
}

// Find the node with the minimum key
Node *treeMinimum(Node *node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// Find the node with the maximum key
Node *treeMaximum(Node *node) {
    while (node->right != NULL) {
        node = node->right;
    }
    return node;
}

// Function to find the successor of a given node
Node *successor(Node *node) {
    if (node != NULL) {
        if (node->right != NULL) {
            return treeMinimum(node->right);
        }
        Node* parentNode = node->parent;
        while (parentNode != NULL && node == parentNode->right) {
            node = parentNode;
            parentNode = parentNode->parent;
        }
        return parentNode;
    } else{
        return NULL;
    }
}

// Function to find the predecessor of a given node
Node *predecessor(Node *node) {
    if (node != NULL) {
        if (node->left != NULL) {
            return treeMaximum(node->left);
        }
        Node* parentNode = node->parent;
        while (parentNode != NULL && node == parentNode->left) {
            node = parentNode;
            parentNode = parentNode->parent;
        }
        return parentNode;
    } else{
        return NULL;
    }
}   

// Free the memory of the tree
void freeTree(Node **root) {
    if (*root != NULL) {
        freeTree(&(*root)->left);
        freeTree(&(*root)->right);
        free(*root);
        *root = NULL; // Set the original root pointer to NULL
    }
}