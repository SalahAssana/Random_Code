#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a task
typedef struct {
    char description[100];
    int completed;
} Task;

// Function to add a new task
void addTask(Task **tasks, int *numTasks) {
    (*tasks) = (Task *) realloc((*tasks), (++(*numTasks)) * sizeof(Task));
    printf("Enter the task description: ");
    fgets((*tasks)[(*numTasks)-1].description, 100, stdin);
    (*tasks)[(*numTasks)-1].completed = 0;
}

// Function to remove a task
void removeTask(Task **tasks, int *numTasks) {
    if (*numTasks > 0) {
        for (int i = 0; i < (*numTasks)-1; i++) {
            strcpy((*tasks)[i].description, (*tasks)[i+1].description);
            (*tasks)[i].completed = (*tasks)[i+1].completed;
        }
        free(*tasks);
        (*numTasks]--;
    } else {
        printf("No tasks to remove.\n");
    }
}

// Function to mark a task as completed
void completeTask(Task **tasks, int *numTasks) {
    if (*numTasks > 0) {
        for (int i = 0; i < (*numTasks); i++) {
            printf("Enter the number of the task to mark as completed: ");
            int num;
            scanf("%d", &num);
            if (i == num-1) {
                (*tasks)[i].completed = 1;
                break;
            } else {
                printf("Invalid task number. Try again.\n");
            }
        }
    } else {
        printf("No tasks to mark as completed.\n");
    }
}

// Function to print all tasks
void printTasks(Task **tasks, int numTasks) {
    if (numTasks > 0) {
        for (int i = 0; i < numTasks; i++) {
            if ((*tasks)[i].completed) {
                printf("Task %d: %s [COMPLETED]\n", i+1, (*tasks)[i].description);
            } else {
                printf("Task %d: %s\n", i+1, (*tasks)[i].description);
            }
        }
    } else {
        printf("No tasks to print.\n");
    }
}

int main() {
    Task *tasks = NULL;
    int numTasks = 0;

    while (1) {
        printf("To-Do List App\n");
        printf("1. Add task\n");
        printf("2. Remove task\n");
        printf("3. Mark task as completed\n");
        printf("4. Print tasks\n");
        printf("5. Quit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTask(&tasks, &numTasks);
                break;
            case 2:
                removeTask(&tasks, &numTasks);
                break;
            case 3:
                completeTask(&tasks, &numTasks);
                break;
            case 4:
                printTasks(&tasks, numTasks);
                break;
            case 5:
                if (numTasks > 0) {
                    free(tasks);
                }
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}