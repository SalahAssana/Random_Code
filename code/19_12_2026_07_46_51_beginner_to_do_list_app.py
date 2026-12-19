# To-Do List App

# Import necessary libraries
import os

# Initialize an empty list to store tasks
tasks = []

def add_task():
    # Get the task from user input
    task = input("Enter a new task: ")
    
    # Add the task to the list
    tasks.append(task)
    
    print(f"Task '{task}' added successfully!")

def remove_task():
    # Get the task number from user input
    task_num = int(input("Enter the task number to remove (1-based): "))
    
    # Check if the task exists in the list
    if task_num <= len(tasks):
        tasks.pop(task_num - 1)
        print(f"Task {task_num} removed successfully!")
    else:
        print("Invalid task number. Task not found.")

def view_tasks():
    # Print all tasks in the list
    for i, task in enumerate(tasks, start=1):
        print(f"{i}. {task}")

if __name__ == '__main__':
    while True:
        os.system('cls' if os.name == 'nt' else 'clear')  # Clear the screen
        
        print("To-Do List App")
        print("1. Add Task")
        print("2. Remove Task")
        print("3. View Tasks")
        print("4. Quit")
        
        choice = input("Choose an option (1/2/3/4): ")
        
        if choice == '1':
            add_task()
        elif choice == '2':
            remove_task()
        elif choice == '3':
            view_tasks()
        elif choice == '4':
            print("Goodbye!")
            break
        else:
            print("Invalid option. Please choose again.")