#include <stdio.h>
#include <stdlib.h>

// Define the structure for the node in the linked list
typedef struct Node {
    int value;
    struct Node* next;
} Node;

// Define the structure for the priority queue
typedef struct PriorityQueue {
    Node* head;
} PriorityQueue;

// Function to create a new node with given value
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a new node into the priority queue
void enqueue(PriorityQueue* pq, int value) {
    Node* newNode = createNode(value);
    if (pq->head == NULL || value <= pq->head->value) {
        newNode->next = pq->head;
        pq->head = newNode;
    } else {
        Node* current = pq->head;
        while (current->next && current->next->value > value) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

// Function to delete the node with the highest priority from the priority queue
void dequeue(PriorityQueue* pq) {
    if (pq->head == NULL) {
        printf("Priority queue is empty\n");
        return;
    }
    Node* temp = pq->head;
    pq->head = pq->head->next;
    free(temp);
}

// Function to retrieve the node with the highest priority from the priority queue
int peek(PriorityQueue* pq) {
    if (pq->head == NULL) {
        printf("Priority queue is empty\n");
        return -1; // Return a sentinel value to indicate an error
    }
    return pq->head->value;
}

// Function to print the priority queue
void printQueue(PriorityQueue* pq) {
    Node* current = pq->head;
    while (current) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    PriorityQueue pq;
    pq.head = NULL;

    // Enqueue some values
    enqueue(&pq, 5);
    enqueue(&pq, 10);
    enqueue(&pq, 3);
    enqueue(&pq, 7);
    enqueue(&pq, 2);

    // Print the priority queue
    printf("Priority queue: ");
    printQueue(&pq);

    // Dequeue some values
    while (1) {
        int value = peek(&pq);
        if (value == -1)
            break;
        dequeue(&pq);
        printf("Dequeued %d\n", value);
    }

    return 0;
}