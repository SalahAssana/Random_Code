% Linear Regression Analysis
% Author: [Your Name]

% Import necessary libraries
import mlreglib.*

% Define synthetic data
x = rand(100, 1);
y = 3 * x + 2 * randn(size(x));

% Define the linear regression function
function [w, b] = linreg(x, y)
    % Initialize weights and bias
    w = zeros(size(x, 2), 1);
    b = 0;
    
    % Calculate the mean of x and y
    mean_x = mean(x);
    mean_y = mean(y);
    
    % Calculate the covariance matrix
    cov_x = (x - mean_x) * (y - mean_y)';
    cov_xy = mean(cov_x);
    
    % Calculate the variance of x
    var_x = mean((x - mean_x).^2);
    
    % Update weights and bias
    w(1) = cov_xy / var_x;
    b = mean_y - w(1) * mean_x;
end

% Perform linear regression
[w, b] = linreg(x, y);

% Visualize the results
figure();
plot(x, y, 'o');
hold on;
x_line = [min(x):0.01:max(x)];
y_line = w(1)*x_line + b;
plot(x_line, y_line);
xlabel('X');
ylabel('Y');
title('Linear Regression Analysis');

% Calculate and display the R^2 value
r2 = 1 - sum((y - (w(1)*x + b)).^2) / sum((y - mean(y)).^2);
disp(['R^2: ', num2str(r2)]);