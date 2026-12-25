% Simple Calculator in MATLAB
%
% This program allows users to perform basic arithmetic operations: 
% addition, subtraction, multiplication, and division.

% Define a function for the calculator
function result = calculator()
    % Initialize variables
    num1 = 0;
    op = '';
    num2 = 0;

    % Prompt user for input
    disp('Simple Calculator');
    disp('-------------------');
    disp('Enter two numbers, followed by an operator (+, -, *, /)');
    inputStr = input('Enter your expression: ','s');

    % Parse the input string and extract numbers and operator
    tokens = strsplit(inputStr,' ');
    num1 = str2double(tokens{1});
    op = tokens{2};
    num2 = str2double(tokens{3});

    % Perform the operation based on the operator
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
                disp('Error: Division by zero!');
                return
            end
    end

    % Display the result
    disp(['Result: ', num2str(result)]);
end

% Run the calculator function when script is executed
calculator();