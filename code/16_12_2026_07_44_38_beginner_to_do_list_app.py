# To-Do List App
# BEGINNER complexity project

# Import necessary modules
import os

# Initialize an empty list to store tasks
tasks = []

def add_task():
    # Ask user for a new task
    new_task = input("Enter a new task: ")
    
    # Add the new task to the list
    tasks.append(new_task)
    
    print(f"Task '{new_task}' added successfully!")

def delete_task():
    # Display all available tasks
    if len(tasks) == 0:
        print("No tasks available.")
    else:
        for i, task in enumerate(tasks):
            print(f"{i+1}. {task}")
        
        # Ask user to select a task to delete
        while True:
            try:
                task_number = int(input("Enter the number of the task to delete (or 0 to cancel): "))
                
                if task_number == 0:
                    return
                
                if task_number <= len(tasks):
                    tasks.pop(task_number-1)
                    print(f"Task deleted successfully!")
                    return
                else:
                    print("Invalid task number. Please try again.")
            except ValueError:
                print("Invalid input. Please enter a valid task number.")

def display_tasks():
    # Display all available tasks
    if len(tasks) == 0:
        print("No tasks available.")
    else:
        for i, task in enumerate(tasks):
            print(f"{i+1}. {task}")

if __name__ == '__main__':
    while True:
        os.system('cls' if os.name == 'nt' else 'clear')
        
        print("To-Do List App")
        print("----------------")
        print("1. Add a task")
        print("2. Delete a task")
        print("3. Display tasks")
        print("4. Exit")
        
        choice = input("Enter your choice: ")
        
        if choice == '1':
            add_task()
        elif choice == '2':
            delete_task()
        elif choice == '3':
            display_tasks()
        elif choice == '4':
            break
        else:
            print("Invalid choice. Please try again.")