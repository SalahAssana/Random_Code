# To-Do List Manager
import datetime

class Task:
    def __init__(self, name, priority, due_date):
        self.name = name
        self.priority = priority
        self.due_date = due_date
        self.reminder_sent = False

class ToDoList:
    def __init__(self):
        self.tasks = []

    def add_task(self, task):
        self.tasks.append(task)

    def remove_task(self, task_name):
        for task in self.tasks:
            if task.name == task_name:
                self.tasks.remove(task)
                return
        print("Task not found.")

    def view_tasks(self):
        for i, task in enumerate(self.tasks, start=1):
            print(f"{i}. {task.name} (Priority: {task.priority}, Due Date: {task.due_date})")

    def prioritize_task(self, task_name, new_priority):
        for task in self.tasks:
            if task.name == task_name:
                task.priority = new_priority
                return
        print("Task not found.")

    def set_reminder(self, task_name):
        for task in self.tasks:
            if task.name == task_name:
                task.reminder_sent = True
                print(f"Reminder sent for {task_name}.")
                return
        print("Task not found.")

def main():
    todo_list = ToDoList()

    while True:
        print("\nTo-Do List Manager")
        print("1. Add Task")
        print("2. Remove Task")
        print("3. View Tasks")
        print("4. Prioritize Task")
        print("5. Set Reminder")
        print("6. Exit")

        choice = input("Choose an option: ")

        if choice == "1":
            name = input("Enter task name: ")
            priority = input("Enter task priority (High, Medium, Low): ").capitalize()
            due_date = input("Enter task due date (YYYY-MM-DD): ")
            todo_list.add_task(Task(name, priority, due_date))
        elif choice == "2":
            task_name = input("Enter task name to remove: ")
            todo_list.remove_task(task_name)
        elif choice == "3":
            todo_list.view_tasks()
        elif choice == "4":
            task_name = input("Enter task name to prioritize: ")
            new_priority = input("Enter new priority (High, Medium, Low): ").capitalize()
            todo_list.prioritize_task(task_name, new_priority)
        elif choice == "5":
            task_name = input("Enter task name to set reminder for: ")
            todo_list.set_reminder(task_name)
        elif choice == "6":
            print("Exiting...")
            break
        else:
            print("Invalid option. Please try again.")

if __name__ == '__main__':
    main()