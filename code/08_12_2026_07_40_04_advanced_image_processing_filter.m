% Image Processing Filter
%
% Author: [Your Name]
%

classdef Filter
    methods
        function obj = Filter()
            % Initialize filter parameters
            obj.blurAmount = 1;
            obj.sharpenAmount = 0;
            obj.edgeDetectionThreshold = 100;
        end
        
        function filteredImage = applyFilter(obj, image)
            % Apply blur effect
            blurredImage = imfilter(image, fspecial('average', [obj.blurAmount obj.blurAmount]), 'replicate');
            
            % Apply sharpen effect
            if obj.sharpenAmount > 0
                sharpenedImage = blurredImage + obj.sharpenAmount * (imfilter(blurredImage, fspecial('laplacian'), 'replicate') - blurredImage);
            else
                sharpenedImage = blurredImage;
            end
            
            % Apply edge detection using Sobel operator
            edges = edge(sharpenedImage, 'sobel');
            
            % Threshold the edges to create binary mask
            thresholdedImage = im2bw(edges > obj.edgeDetectionThreshold / 255);
            
            % Combine original image with filtered and thresholded edges
            filteredImage = uint8(cat(3, image, sharpenedImage, thresholdedImage));
        end
    end
end

% Test the filter
filterObj = Filter();
image = imread('path_to_your_image.jpg');  % replace with your image path
filteredImage = filterObj.applyFilter(image);
imshow(filteredImage);  % display the filtered image
```
