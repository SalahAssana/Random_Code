#include <iostream>
#include <vector>
#include <map>

using namespace std;

struct Grade {
    string name;
    double assignments, quizzes, exams, average;
};

Grade calculateStudentGrade(map<string, vector<double>> scores) {
    Grade studentGrade;
    
    // Calculate total score
    double total = 0;
    for (auto& pair : scores) {
        total += accumulate(pair.second.begin(), pair.second.end(), 0.0);
    }
    
    // Calculate average score
    studentGrade.average = total / scores.size();
    
    // Calculate assignments, quizzes, and exams scores
    vector<double> totals(3);
    for (auto& pair : scores) {
        for (int i = 0; i < 3; ++i) {
            totals[i] += pair.second[i];
        }
    }
    
    studentGrade.assignments = totals[0];
    studentGrade.quizzes = totals[1];
    studentGrade.exams = totals[2];
    
    return studentGrade;
}

int main() {
    map<string, vector<double>> scores = {
        {"John", {85.0, 90.0, 95.0}},
        {"Jane", {80.0, 85.0, 90.0}},
        {"Bob", {75.0, 80.0, 85.0}}
    };
    
    for (auto& pair : scores) {
        Grade studentGrade = calculateStudentGrade(map<string, vector<double>>{{pair.first, pair.second}});
        
        cout << "Student: " << pair.first << endl;
        cout << "Assignments: " << studentGrade.assignments << endl;
        cout << "Quizzes: " << studentGrade.quizzes << endl;
        cout << "Exams: " << studentGrade.exams << endl;
        cout << "Average: " << studentGrade.average << endl;
        cout << endl;
    }
    
    return 0;
}