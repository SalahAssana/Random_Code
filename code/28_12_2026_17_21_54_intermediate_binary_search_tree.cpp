#include <iostream>
using namespace std;

// Node structure to represent each node in the BST
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Function to create a new node with given data
Node* newNode(int data) {
    Node* temp = new Node();
    temp->data = data;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

// Function to insert a new node with given data into the BST
void insert(Node*& root, int data) {
    if (root == NULL) {
        root = newNode(data);
        return;
    }

    Node* prev = NULL;
    Node* curr = root;

    while (curr != NULL) {
        prev = curr;
        if (data < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (data < prev->data) {
        prev->left = newNode(data);
    } else {
        prev->right = newNode(data);
    }
}

// Function to search for a node with given data in the BST
bool search(Node* root, int data) {
    while (root != NULL) {
        if (data == root->data) {
            return true;
        }

        if (data < root->data) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return false;
}

// Function to delete a node with given data from the BST
void deleteNode(Node*& root, int data) {
    Node* temp = NULL;

    if (root == NULL) {
        return;
    }

    if (data < root->data) {
        deleteNode(root->left, data);
    } else if (data > root->data) {
        deleteNode(root->right, data);
    } else {
        // Node with no children
        if (root->left == NULL && root->right == NULL) {
            temp = root;
            root = NULL;
            delete temp;
            return;
        }

        // Node with one child
        if ((root->left == NULL) ^ (root->right == NULL)) {
            temp = root;
            root = (root->left != NULL) ? root->left : root->right;
            delete temp;
            return;
        }

        // Node with two children
        temp = root;
        root = minNode(root->right);
        delete temp;
    }
}

// Function to find the minimum node in a given tree
Node* minNode(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

int main() {
    Node* root = NULL;

    insert(root, 5);
    insert(root, 3);
    insert(root, 7);
    insert(root, 2);
    insert(root, 4);
    insert(root, 6);
    insert(root, 8);

    cout << "Is 3 in the tree? " << (search(root, 3) ? "Yes" : "No") << endl;
    cout << "Is 9 in the tree? " << (search(root, 9) ? "Yes" : "No") << endl;

    deleteNode(root, 4);

    return 0;
}