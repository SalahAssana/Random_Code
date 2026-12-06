#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Student struct to hold student information
struct Student {
    string name;
    vector<int> grades;
};

// Function to calculate average grade for a student
double calculateAverage(const Student& student) {
    int sum = 0;
    for (int grade : student.grades) {
        sum += grade;
    }
    return static_cast<double>(sum) / student.grades.size();
}

// Function to print student information
void printStudentInfo(const Student& student) {
    cout << "Name: " << student.name << endl;
    cout << "Average Grade: " << calculateAverage(student) << endl;
    cout << endl;
}

int main() {
    // Initialize students vector
    vector<Student> students = {};

    try {
        // Add students to the vector
        students.push_back({{"John", {85, 90, 78, 92}});
        students.push_back({{"Jane", {95, 98, 88, 96}});

        // Print student information
        for (const auto& student : students) {
            printStudentInfo(student);
        }
    } catch (out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}