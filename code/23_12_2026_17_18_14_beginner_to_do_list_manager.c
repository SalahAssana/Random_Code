#include <stdio.h>
#include <stdlib.h>

// Define the structure for each to-do list item
typedef struct {
    char task[100];
    int completed;
} TodoItem;

// Define the maximum number of tasks in the list
#define MAX_TASKS 10

// Function to add a new task to the list
void addTask(TodoItem *tasks, int *numTasks) {
    if (*numTasks < MAX_TASKS) {
        printf("Enter the new task: ");
        fgets(tasks[*numTasks].task, sizeof(tasks[0].task), stdin);
        tasks[*numTasks].completed = 0;
        (*numTasks)++;
    } else {
        printf("To-do list is full!\n");
    }
}

// Function to remove a task from the list
void removeTask(TodoItem *tasks, int *numTasks) {
    if (*numTasks > 0) {
        (*numTasks)--;
        for (int i = 0; i < *numTasks; i++) {
            strcpy(tasks[i].task, tasks[i+1].task);
            tasks[i].completed = tasks[i+1].completed;
        }
    } else {
        printf("To-do list is empty!\n");
    }
}

// Function to mark a task as completed
void completeTask(TodoItem *tasks, int numTasks, int taskNum) {
    if (taskNum >= 0 && taskNum < numTasks) {
        tasks[taskNum].completed = 1;
    } else {
        printf("Invalid task number!\n");
    }
}

// Main function
int main() {
    TodoItem tasks[MAX_TASKS];
    int numTasks = 0;

    while (1) {
        printf("To-do list manager:\n");
        printf("1. Add a new task\n");
        printf("2. Remove a task\n");
        printf("3. Mark a task as completed\n");
        printf("4. Quit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTask(tasks, &numTasks);
                break;
            case 2:
                if (numTasks > 0) {
                    removeTask(tasks, &numTasks);
                }
                break;
            case 3: {
                int taskNum;
                printf("Enter the task number to mark as completed: ");
                scanf("%d", &taskNum);
                completeTask(tasks, numTasks, taskNum);
                break;
            }
            case 4:
                for (int i = 0; i < numTasks; i++) {
                    if (!tasks[i].completed) {
                        printf("Task %s is still pending...\n", tasks[i].task);
                    } else {
                        printf("Task %s has been completed!\n", tasks[i].task);
                    }
                }
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}