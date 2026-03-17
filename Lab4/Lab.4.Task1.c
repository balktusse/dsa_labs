#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "binaryTree.h"

// binaryTree.c is also part of exercise 1

int main() {
    // Initialize an empty tree
    Node *root = NULL;

    // Test 1: Insert nodes
    int keys[] = {5, 3, 7, 2, 4, 6, 8};
    int numKeys = sizeof(keys) / sizeof(keys[0]);
    for (int i = 0; i < numKeys; i++) {
        root = insert(root, keys[i]);
    }

    // Test 2: Search nodes
    assert(search(root, 3) != NULL);
    assert(search(root, 8) != NULL);
    assert(search(root, 10) == NULL);

    // Test 3: Find minimum and maximum
    assert(treeMinimum(root)->key == 2);
    assert(treeMaximum(root)->key == 8);

    // Test 4: Check tree depth and size
    int expectedDepth = 3; // Assuming depth starts at 1 for root node
    int expectedSize = 7;
    assert(depth(root) == expectedDepth);
    assert(size(root) == expectedSize);
    printf("Depth: %d\n", depth(root));
    printf("Size: %d\n", size(root));

    // Test 5: Delete nodes
    // Node with one child
    Node *nodeToDelete = search(root, 3);
    if (nodeToDelete != NULL) {
        root = deleteNode(root, nodeToDelete);
    }

    // Node with two children
    nodeToDelete = search(root, 7);
    if (nodeToDelete != NULL) {
        root = deleteNode(root, nodeToDelete);
    }
    
    assert(search(root, 3) == NULL);
    assert(search(root, 7) == NULL);

    // Test 6: Inorder tree walk (Should print sorted keys of the remaining nodes)
    printf("Inorder Tree Walk: ");
    inorderTreeWalk(root);
    printf("\n");

    // Test 7: Test successor and predecessor
    Node *pred = predecessor(search(root, 4));
    Node *succ = successor(search(root, 4));
    if (pred != NULL) {
        printf("Predecessor of node: %d\n", pred->key);
    } else {
        printf("node doesn't exist or has no predecessor\n");
    }
    if (succ != NULL) {
        printf("Successor of node: %d\n", succ->key);
    } else {
        printf("node doesn't exist or has no successor\n");
    }

    // Test 8: Free the tree
    freeTree(&root);
    assert(root == NULL);

    printf("All tests passed successfully.\n");

    return 0;
}