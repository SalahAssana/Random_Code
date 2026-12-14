#include <stdio.h>
#include <stdlib.h>

// Define structure for node in binary search tree
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Function to create a new node with given data
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert a node into the binary search tree
Node* insertNode(Node* root, int data) {
    if (root == NULL || root->data >= data) {
        Node* newRoot = createNode(data);
        if (root != NULL && root->data > data) {
            newRoot->left = root;
            root->right = NULL;
        }
        return newRoot;
    } else {
        root->right = insertNode(root->right, data);
        return root;
    }
}

// Function to delete a node from the binary search tree
Node* deleteNode(Node* root, int data) {
    if (root == NULL) return root;

    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        Node* temp = root;
        root = root->left ? root->left : root->right;
        free(temp);
    }
    return root;
}

// Function to perform in-order traversal of the binary search tree
void inorderTraversal(Node* root) {
    if (root == NULL) return;

    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
}

// Main function to test the implementation
int main() {
    Node* root = createNode(8);
    root = insertNode(root, 3);
    root = insertNode(root, 10);
    root = insertNode(root, 1);
    root = insertNode(root, 6);
    root = insertNode(root, 14);
    root = insertNode(root, 4);
    root = insertNode(root, 7);
    root = insertNode(root, 13);

    printf("In-order traversal: ");
    inorderTraversal(root);
    printf("\n");

    root = deleteNode(root, 10);

    printf("After deleting node with data 10:\n");
    printf("In-order traversal: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}