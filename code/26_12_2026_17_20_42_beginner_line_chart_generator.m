% Line Chart Generator
% BEGINNER complexity project

% Import necessary libraries
import matplotlib.pyplot as plt

% Define synthetic data (x and y values)
x = [1:10];
y1 = 2 * x + 3;
y2 = 5 - 0.5 * x;

% Create the figure and axis
figure
ax = gca();

% Plot the lines
plot(ax, x, y1, 'b', 'LineWidth', 2);
hold on
plot(ax, x, y2, 'r', 'LineWidth', 2);

% Set title and labels
title('Line Chart Generator');
xlabel('X-axis');
ylabel('Y-axis');

% Show the plot
drawnow;