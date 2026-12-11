#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in the binary search tree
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
    if (!root) {
        root = createNode(data);
    } else if (data < root->data) {
        root->left = insertNode(root->left, data);
    } else if (data > root->data) {
        root->right = insertNode(root->right, data);
    }
    return root;
}

// Function to find a node in the binary search tree
Node* findNode(Node* root, int data) {
    if (!root || root->data == data)
        return root;
    if (data < root->data)
        return findNode(root->left, data);
    return findNode(root->right, data);
}

// Function to delete a node from the binary search tree
Node* deleteNode(Node* root, int data) {
    if (!root)
        return root;

    if (data == root->data) {
        // Node found, remove it
        if (!root->left && !root->right) {
            free(root);
            return NULL;
        } else if (!root->left) {
            Node* temp = root;
            root = root->right;
            free(temp);
            return root;
        } else if (!root->right) {
            Node* temp = root;
            root = root->left;
            free(temp);
            return root;
        }

        // Node has two children, find the replacement
        Node* temp = root;
        root = maxNode(root->left);
        free(temp);
        root->left = deleteNode(root->left, root->data);
    } else if (data < root->data)
        root->left = deleteNode(root->left, data);
    else
        root->right = deleteNode(root->right, data);

    return root;
}

// Function to find the maximum node in a subtree
Node* maxNode(Node* root) {
    Node* temp = root;
    while (temp && temp->right)
        temp = temp->right;
    return temp;
}

int main() {
    // Create an empty binary search tree
    Node* root = NULL;

    // Insert nodes into the binary search tree
    root = insertNode(root, 8);
    root = insertNode(root, 3);
    root = insertNode(root, 10);
    root = insertNode(root, 1);
    root = insertNode(root, 6);
    root = insertNode(root, 14);
    root = insertNode(root, 4);
    root = insertNode(root, 7);
    root = insertNode(root, 13);

    // Search for a node in the binary search tree
    Node* found = findNode(root, 10);
    if (found)
        printf("Found node with data %d\n", found->data);
    else
        printf("Node not found\n");

    // Delete a node from the binary search tree
    root = deleteNode(root, 6);

    return 0;
}