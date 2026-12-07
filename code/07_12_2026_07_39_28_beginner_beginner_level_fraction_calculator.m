% Beginner-Level Fraction Calculator
% This script is designed for beginners to learn basic arithmetic operations
% on fractions.

function result = fractionCalculator(a, b, op)
    % Define function to add two fractions
    if strcmp(op, 'add')
        numerator = a.numerator * b.denominator + b.numerator * a.denominator;
        denominator = a.denominator * b.denominator;
        gcd = gcd(numerator, denominator);
        result.numerator = numerator / gcd;
        result.denominator = denominator / gcd;

    % Define function to subtract two fractions
    elseif strcmp(op, 'subtract')
        numerator = a.numerator * b.denominator - b.numerator * a.denominator;
        denominator = a.denominator * b.denominator;
        gcd = gcd(numerator, denominator);
        result.numerator = numerator / gcd;
        result.denominator = denominator / gcd;

    % Define function to multiply two fractions
    elseif strcmp(op, 'multiply')
        numerator = a.numerator * b.numerator;
        denominator = a.denominator * b.denominator;
        gcd = gcd(numerator, denominator);
        result.numerator = numerator / gcd;
        result.denominator = denominator / gcd;

    % Define function to divide two fractions
    elseif strcmp(op, 'divide')
        numerator = a.numerator * b.denominator;
        denominator = a.denominator * b.numerator;
        gcd = gcd(numerator, denominator);
        result.numerator = numerator / gcd;
        result.denominator = denominator / gcd;

    % Error handling for invalid operations
    else
        error('Invalid operation. Please use add, subtract, multiply or divide.');
    end

end

% Function to calculate the greatest common divisor (GCD) of two numbers
function gcdValue = gcd(a, b)
    while mod(b, a) ~= 0
        a = mod(b, a);
        b = a;
    end
    gcdValue = a;

end

% Example usage:
a = Fraction(1, 2);  % Define fraction 1/2
b = Fraction(1, 3);  % Define fraction 1/3
result = fractionCalculator(a, b, 'add');
fprintf('The sum of 1/2 and 1/3 is %d/%d.\n', result.numerator, result.denominator);

classdef Fraction < handle
    properties
        numerator
        denominator
    end

    methods
        function obj = Fraction(n, d)
            if d == 0
                error('Denominator cannot be zero.');
            else
                obj.numerator = n;
                obj.denominator = d;
            end
        end
    end
end