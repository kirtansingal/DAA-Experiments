#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct Node* insert(struct Node* root, int data) {
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}

struct Node* recursiveSearch(struct Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;

    if (key < root->data)
        return recursiveSearch(root->left, key);

    return recursiveSearch(root->right, key);
}

struct Node* iterativeSearch(struct Node* root, int key) {
    while (root != NULL) {
        if (root->data == key)
            return root;

        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return NULL;
}

int main() {
    struct Node* root = NULL;
    int n, value, key;
    clock_t start, end;
    double recursiveTime, iterativeTime;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    start = clock();
    struct Node* r1 = recursiveSearch(root, key);
    end = clock();

    recursiveTime = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    struct Node* r2 = iterativeSearch(root, key);
    end = clock();

    iterativeTime = (double)(end - start) / CLOCKS_PER_SEC;

    if (r1 != NULL)
        printf("Recursive Search: Element found\n");
    else
        printf("Recursive Search: Element not found\n");

    if (r2 != NULL)
        printf("Iterative Search: Element found\n");
    else
        printf("Iterative Search: Element not found\n");

    printf("Recursive Search Time: %f seconds\n", recursiveTime);
    printf("Iterative Search Time: %f seconds\n", iterativeTime);

    return 0;
}