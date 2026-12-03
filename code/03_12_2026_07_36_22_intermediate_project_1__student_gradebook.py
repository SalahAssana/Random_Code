# Student Gradebook Program

class StudentGradeBook:
    def __init__(self):
        self.students = {}

    def add_student(self, student_name):
        if student_name not in self.students:
            self.students[student_name] = {'grades': [], 'average': 0}
            print(f"Student {student_name} added to the gradebook.")
        else:
            print("Student already exists. Please remove or update.")

    def remove_student(self, student_name):
        if student_name in self.students:
            del self.students[student_name]
            print(f"Student {student_name} removed from the gradebook.")
        else:
            print("Student not found. Please check spelling and try again.")

    def add_grade(self, student_name, grade):
        if student_name in self.students:
            self.students[student_name]['grades'].append(grade)
            print(f"Grade {grade} added for student {student_name}.")
        else:
            print("Student not found. Please check spelling and try again.")

    def calculate_average(self, student_name):
        if student_name in self.students:
            total = sum(self.students[student_name]['grades'])
            average = total / len(self.students[student_name]['grades'])
            self.students[student_name]['average'] = average
            print(f"Average grade for {student_name} is {average}.")
        else:
            print("Student not found. Please check spelling and try again.")

    def display_grades(self):
        for student, info in self.students.items():
            print(f"{student}'s grades: {info['grades']}")
            if info['grades']:
                print(f"Average grade: {info['average']:.2f}")

def main():
    gradebook = StudentGradeBook()
    
    while True:
        print("\n1. Add student")
        print("2. Remove student")
        print("3. Add grade")
        print("4. Calculate average")
        print("5. Display grades")
        print("6. Exit")
        
        choice = input("Choose an option: ")
        
        if choice == "1":
            student_name = input("Enter student name: ")
            gradebook.add_student(student_name)
        elif choice == "2":
            student_name = input("Enter student name: ")
            gradebook.remove_student(student_name)
        elif choice == "3":
            student_name = input("Enter student name: ")
            grade = float(input("Enter grade (0-100): "))
            gradebook.add_grade(student_name, grade)
        elif choice == "4":
            student_name = input("Enter student name: ")
            gradebook.calculate_average(student_name)
        elif choice == "5":
            gradebook.display_grades()
        elif choice == "6":
            break
        else:
            print("Invalid option. Please try again.")

if __name__ == '__main__':