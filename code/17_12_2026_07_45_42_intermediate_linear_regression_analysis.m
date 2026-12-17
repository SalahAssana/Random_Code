% Linear Regression Analysis
%
% This MATLAB script implements a linear regression model to predict 
% continuous outcomes from independent variables using numerical methods 
% and data visualization techniques.

% Load sample data (synthetic)
load('data.mat');

% Define the function to calculate the mean squared error (MSE)
function mse = mean_squared_error(y, y_pred)
    mse = 0.5 * sum((y - y_pred).^2);
end

% Define the linear regression function
function beta = linear_regression(X, y)
    % Calculate the coefficients
    X_transpose = X';
    inv_XTX = (X_transpose * X)^(-1) * X_transpose;
    beta = inv_XTX * X' * y;
end

% Main script
if nargin == 0
    clear;
    clc;
end

% Load the data
load('data.mat');

% Split the data into training and testing sets (80/20)
train_size = floor(size(X,1) * 0.8);
X_train = X(1:train_size,:);
y_train = y(1:train_size);
X_test = X(train_size+1:end,:);
y_test = y(train_size+1:end);

% Train the model
beta = linear_regression(X_train, y_train);

% Make predictions on the training data
y_pred_train = X_train * beta;

% Calculate the mean squared error (MSE) for the training data
mse_train = mean_squared_error(y_train, y_pred_train);
fprintf('Training MSE: %f\n', mse_train);

% Make predictions on the testing data
y_pred_test = X_test * beta;

% Calculate the mean squared error (MSE) for the testing data
mse_test = mean_squared_error(y_test, y_pred_test);
fprintf('Testing MSE: %f\n', mse_test);

% Visualize the results
figure;
plot(X_train(:,1), y_train, 'o');
hold on;
plot(X_train(:,1), y_pred_train, '-');
xlabel('Independent Variable');
ylabel('Dependent Variable');
title('Linear Regression Analysis');

% Save the figure
savefig('linear_regression_analysis.fig');