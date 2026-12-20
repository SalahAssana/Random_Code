#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Function to evaluate mathematical expression
double calculate(string expression) {
    double result = 0;
    int sign = 1; // +1 for addition and -1 for subtraction
    string number = "";

    // Iterate through the expression
    for (int i = 0; i < expression.size(); i++) {
        char c = expression[i];

        // Check if character is a digit or dot
        if (isdigit(c) || c == '.') {
            number += c;
        }
        // Check if character is an operator (+, -, *, /)
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (!number.empty()) {
                double num = stod(number);
                result += sign * num;
                number = "";
                sign = (c == '+') ? 1 : ((c == '-') ? -1 : ((c == '*') ? 1 : -1));
            }
        }
    }

    // Evaluate the last number
    if (!number.empty()) {
        double num = stod(number);
        result += sign * num;
    }

    return result;
}

int main() {
    string expression;
    cout << "Enter a mathematical expression: ";
    getline(cin, expression);

    double result = calculate(expression);
    cout << "Result: " << result << endl;

    return 0;
}