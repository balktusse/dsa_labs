#include <stdio.h>
#include <stdlib.h>
#include "binaryTree.h"
#include "load_file.h"

int main() {
    Node *root = NULL;

    const char* file_name = "sorting_problems/test-100-1-problem";
    int *arr = load_file(file_name);
    int size = arr[0];

    for (int i = 0; i < size; i++) {
        root = insert(root, arr[i]);
    }

    printf("Sorted order: ");
    inorderTreeWalk(root);
    printf("\n");

    freeTree(&root);

    return 0;
}