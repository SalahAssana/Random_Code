% Simple Calculator
% A simple calculator that performs basic arithmetic operations

% Define input variables
num1 = 0;
op = '';
num2 = 0;

% Get user inputs for numbers and operator
while true
    num1 = input('Enter first number: ');
    op = input('Enter operator (+, -, *, /): ', 's');
    if length(op) ~= 1 || ~any(strcmp(op, {'+', '-', '*', '/'}))
        disp('Invalid operator. Please try again.');
    else
        break;
    end
end

while true
    num2 = input('Enter second number: ');
    if isnan(num2)
        disp('Invalid input. Please enter a valid number.');
    else
        break;
    end
end

% Perform arithmetic operation based on the operator
switch op
    case '+'
        result = num1 + num2;
    case '-'
        result = num1 - num2;
    case '*'
        result = num1 * num2;
    case '/'
        if num2 ~= 0
            result = num1 / num2;
        else
            disp('Error: Division by zero is not allowed.');
            return;
        end
end

% Display the result
disp(['The result is: ', num2str(result)]);