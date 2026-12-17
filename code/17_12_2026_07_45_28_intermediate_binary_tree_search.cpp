#include <iostream>
using namespace std;

// Define a struct for the tree node
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Function to create a new tree node
Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Recursive function for in-order traversal
void inOrder(Node* root) {
    if (root == NULL)
        return;

    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

// Iterative function for pre-order traversal
void preOrderIterative(Node* root) {
    if (root == NULL)
        return;

    stack<Node*> nodeStack;
    Node* currentNode = root;

    while (1) {
        while (currentNode != NULL) {
            cout << currentNode->data << " ";
            nodeStack.push(currentNode);
            currentNode = currentNode->left;
        }

        if (nodeStack.empty())
            break;

        currentNode = nodeStack.top();
        nodeStack.pop();
        currentNode = currentNode->right;
    }
}

// Function for binary search
bool binarySearch(Node* root, int target) {
    if (root == NULL)
        return false;

    if (target < root->data)
        return binarySearch(root->left, target);
    else if (target > root->data)
        return binarySearch(root->right, target);

    return true;
}

int main() {
    // Create the tree
    Node* root = createNode(8);
    root->left = createNode(3);
    root->right = createNode(10);
    root->left->left = createNode(1);
    root->left->right = createNode(6);
    root->right->left = createNode(9);
    root->right->right = createNode(14);

    // In-order traversal
    cout << "In-order traversal: ";
    inOrder(root);
    cout << endl;

    // Pre-order iterative traversal
    cout << "Pre-order traversal (iterative): ";
    preOrderIterative(root);
    cout << endl;

    // Binary search test
    int target = 6;
    if (binarySearch(root, target)) {
        cout << "Target found: " << target << endl;
    } else {
        cout << "Target not found: " << target << endl;
    }

    return 0;
}