#include <iostream>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

void evaluateRPN(const string& expression) {
    stack<double> numbers;
    for (char c : expression) {
        if (isdigit(c)) {
            double num = 0;
            while (isdigit(c)) {
                num = num * 10 + (c - '0');
                c = next(c, expression);
            }
            numbers.push(num);
        } else if (c == '.') {
            // Handle decimal point
            cout << "Error: Not implemented yet." << endl;
            return;
        } else {
            double b = numbers.top();
            numbers.pop();
            double a = numbers.top();
            numbers.pop();

            switch (c) {
                case '+':
                    numbers.push(a + b);
                    break;
                case '-':
                    numbers.push(a - b);
                    break;
                case '*':
                    numbers.push(a * b);
                    break;
                case '/':
                    if (b == 0) {
                        cout << "Error: Division by zero." << endl;
                        return;
                    }
                    numbers.push(a / b);
                    break;
                default:
                    cout << "Error: Invalid operator." << endl;
                    return;
            }
        }
    }

    cout << "Result: " << numbers.top() << endl;
}

char next(char c, const string& expression) {
    for (int i = 0; i < expression.size(); ++i) {
        if (expression[i] == c) {
            return expression[i + 1];
        }
    }
    return '\0';
}

int main() {
    string expression;
    cout << "Enter a Reverse Polish Notation expression: ";
    getline(cin, expression);

    evaluateRPN(expression);

    return 0;
}