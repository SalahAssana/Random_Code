% Image Filtering Algorithm using Convolutional Neural Networks (CNNs)

classdef ImageFilter
    methods
        function obj = ImageFilter(filterSize)
            % Constructor: Initialize filter size and weights
            obj.filterSize = filterSize;
            obj.weights = zeros(filterSize);
            for i = 1:filterSize^2
                obj.weights(i) = randn;
            end
        end
        
        function filteredImage = applyFilter(image, obj)
            % Apply the image filter using convolution and activation functions
            [rows, cols, channels] = size(image);
            filteredRows = rows - (obj.filterSize - 1);
            filteredCols = cols - (obj.filterSize - 1);
            
            filteredImage = zeros(filteredRows, filteredCols, channels);
            for i = 1:filteredRows
                for j = 1:filteredCols
                    for k = 1:channels
                        pixelValue = 0;
                        for m = 1:obj.filterSize
                            for n = 1:obj.filterSize
                                if (m + i - 1 <= rows) && (n + j - 1 <= cols)
                                    pixelValue = pixelValue + obj.weights((m-1)*obj.filterSize+n) * image(i+m-1, j+n-1, k);
                                end
                            end
                        end
                        filteredImage(i,j,k) = activation(pixelValue);
                    end
                end
            end
        end
        
        function output = activation(input)
            % Activation function for the CNN
            if input > 0
                output = input;
            else
                output = exp(input);
            end
        end
    end
end

% Test the ImageFilter class with a synthetic image
if true
    filterSize = 3;
    imgRows = 10;
    imgCols = 10;
    channels = 1;
    
    % Create a synthetic image
    image = zeros(imgRows, imgCols, channels);
    for i = 1:imgRows
        for j = 1:imgCols
            if (i <= 2) || ((i > 4) && (j < 3))
                image(i,j,1) = 255;
            end
        end
    end
    
    % Create an instance of the ImageFilter class
    obj = ImageFilter(filterSize);
    
    % Apply the filter to the synthetic image
    filteredImage = obj.applyFilter(image, obj);
    
    % Display the original and filtered images
    subplot(1,2,1); imshow(image,[]); title('Original Image');
    subplot(1,2,2); imshow(filteredImage,[]); title('Filtered Image');
else
end