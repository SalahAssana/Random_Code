#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

struct Student {
    string name;
    vector<int> scores; // list of scores for each subject
};

// Function to calculate average grade for a student
double calculateAverageGrade(const Student& student) {
    int sum = 0;
    for (int score : student.scores) {
        sum += score;
    }
    return static_cast<double>(sum) / student.scores.size();
}

// Function to calculate overall average grade for all students
double calculateOverallAverageGrade(const vector<Student>& students) {
    double totalSum = 0.0;
    int totalStudents = students.size();

    // Calculate the sum of all grades
    for (const auto& student : students) {
        totalSum += calculateAverageGrade(student) * student.scores.size();
    }

    return totalSum / (totalStudents * students[0].scores.size());
}

int main() {
    vector<Student> students = {
        {"Alice", {85, 90, 78}},
        {"Bob", {92, 88, 95}},
        {"Charlie", {80, 75, 82}}
    };

    double overallAverageGrade = calculateOverallAverageGrade(students);

    cout << "Student Grades:" << endl;
    for (const auto& student : students) {
        cout << "Name: " << student.name << ", Average Grade: " << calculateAverageGrade(student) << endl;
    }

    cout << "Overall Average Grade: " << overallAverageGrade << endl;

    return 0;
}