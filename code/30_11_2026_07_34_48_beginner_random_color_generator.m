% Random Color Generator

% Define the range of possible RGB values (0-255)
red_range = 0:255;
green_range = 0:255;
blue_range = 0:255;

% Generate random RGB values
red_value = randi(red_range);
green_value = randi(green_range);
blue_value = randi(blue_range);

% Convert the RGB values to a hexadecimal string
color_hex = sprintf('#%02x%02x%02x', red_value, green_value, blue_value);

% Display the generated color
figure;
imshow(reshape([red_value/255; green_value/255; blue_value/255], [1 3]), []);
title('Random Color');