% Project 5: Temperature Converter

% Define temperature conversion factors
celsiusToFahrenheit = (9/5) + 32;

% Function to convert Celsius to Fahrenheit
function fahrenheit = celsiusToFahrenheitConverter(celsius)
    fahrenheit = celsius * celsiusToFahrenheit;
end

% Main program
clear all; close all; clc;

while true
    % Display menu
    disp('Temperature Converter Menu:');
    disp('1. Convert Celsius to Fahrenheit');
    disp('2. Quit');

    % Get user input
    choice = input('Enter your choice (1 or 2): ');

    % Convert Celsius to Fahrenheit
    if choice == 1
        celsius = input('Enter temperature in Celsius: ');
        fahrenheit = celsiusToFahrenheitConverter(celsius);
        disp([num2str(celsius) ' degrees Celsius is equal to ' num2str(fahrenheit) ' degrees Fahrenheit']);
    elseif choice == 2
        break;
    else
        disp('Invalid choice. Please enter 1 or 2.');
    end
end

% End program
disp('Goodbye!');