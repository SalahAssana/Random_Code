% Linear Regression Fitter
%
% This program fits a linear regression model to synthetic data and visualizes
% the results using scatter plots and confidence intervals.

function linear_regression_fitter()
    % Import necessary libraries
    import mlr.*;
    import statistics.*;

    % Synthetic data generation
    num_samples = 100;
    x = rand(num_samples, 1);
    y = 3 * x + 2 + randn(num_samples, 1);

    % Data preprocessing
    [x_mean, x_std] = zscore(x);
    y_mean = mean(y);
    y_std = std(y);

    % Linear regression fitting
    linear_regression_model = fitlm(x, y);
    coefficients = linear_regression_model.Coefficients;
    R_squared = linear_regression_model.Rsquared;

    % Visualization
    figure;
    scatter(x, y);
    hold on;
    x_values = [min(x) max(x)];
    y_values = linear_regression_model.Fitted;
    plot(x_values, y_values, 'r');
    xlabel('X');
    ylabel('Y');
    title(['Linear Regression Fit (R^2 = ', num2str(R_squared), ')']);

    % Confidence intervals
    confidence_interval = 0.95;
    [lower_bound, upper_bound] = confidence_intervals(linear_regression_model);
    figure;
    scatter(x, y);
    hold on;
    x_values = [min(x) max(x)];
    y_values = linear_regression_model.Fitted;
    plot(x_values, y_values, 'r');
    x_lower_bound = x_mean + (x_std * tinv(confidence_interval / 2, size(linear_regression_model.Coefficients, 1)));
    x_upper_bound = x_mean + (x_std * tinv((1 - confidence_interval / 2), size(linear_regression_model.Coefficients, 1)));
    plot([min(x) max(x)], [lower_bound * x_values(1) + coefficients(2); upper_bound * x_values(2) + coefficients(2)], 'g');
    xlabel('X');
    ylabel('Y');
    title(['Linear Regression Fit with Confidence Intervals (R^2 = ', num2str(R_squared), ')']);
end

function [lower_bound, upper_bound] = confidence_intervals(linear_regression_model)
    % Calculate the standard error
    std_error = linear_regression_model.Sigma / sqrt(size(linear_regression_model.DesignMatrix, 1));

    % Calculate the t-values for the desired confidence level
    t_value = tinv(0.975, size(linear_regression_model.Coefficients, 1) - 1);

    % Calculate the confidence intervals
    lower_bound = linear_regression_model.Coefficients - (t_value * std_error);
    upper_bound = linear_regression_model.Coefficients + (t_value * std_error);
end