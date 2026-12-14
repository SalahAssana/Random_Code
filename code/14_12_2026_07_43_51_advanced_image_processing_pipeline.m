% Image Processing Pipeline
% ADVANCED Complexity Project

% Import necessary libraries
import java.awt.*;
import org.opencv.core.*;
import org.opencv.imgcodecs.*;
import org.opencv.imgproc.*;

class ImageProcessor {
    % Constructor to initialize the image processor
    function obj = ImageProcessor()
        % Initialize OpenCV objects
        obj.grayImage = Mat.zeros(1, 1, CV_8UC1);
        obj.colorImage = Mat.zeros(1, 1, CV_8UC3);
    end

    % Method to load an image and convert it to grayscale
    function [grayImage] = convertToGrayscale(filename)
        % Load the color image using OpenCV
        colorImage = imread(filename);

        % Convert the color image to grayscale using OpenCV
        grayImage = cvtColor(colorImage, COLOR_BGR2GRAY);
    end

    % Method to apply thresholding to an image
    function [thresholdedImage] = applyThreshold(grayImage)
        % Apply Otsu's thresholding algorithm to the grayscale image
        thresholdedImage = threshold(grayImage, 0, 255, THRESH_BINARY + CV_FCV_OTSUS);

        % Invert the binary image to get the desired output
        thresholdedImage = ~thresholdedImage;
    end

    % Method to detect contours in an image
    function [contours] = detectContours(thresholdedImage)
        % Find contours in the thresholded image using OpenCV
        contours = findContours(thresholdedImage, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    end

    % Main method to demonstrate the image processing pipeline
    function main()
        % Create an instance of the ImageProcessor class
        processor = ImageProcessor();

        % Load an example image and convert it to grayscale
        filename = 'example.jpg';
        grayImage = processor.convertToGrayscale(filename);

        % Apply thresholding to the grayscale image
        thresholdedImage = processor.applyThreshold(grayImage);

        % Detect contours in the thresholded image
        contours = processor.detectContours(thresholdedImage);

        % Display the detected contours
        for contour = contours
            drawContours(grayImage, [contour], 0, Scalar(0, 255, 0), 2);
        end

        % Display the processed image with detected contours
        imshow(grayImage);
    end
end

% Run the main method if this script is executed directly
if ~exist('ImageProcessor', 'class')
    ImageProcessor();
end