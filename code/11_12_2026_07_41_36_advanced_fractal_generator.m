% Fractal Generator
%
% This program generates fractals using recursion and mathematical formulas,
% allowing users to adjust parameters and view the results.

classdef FractalGenerator < handle
    properties
        maxDepth
        minSize
        maxSize
    end
    
    methods
        function obj = FractalGenerator(maxDepth, minSize, maxSize)
            obj.maxDepth = maxDepth;
            obj.minSize = minSize;
            obj.maxSize = maxSize;
        end
        
        function plotFractal(obj, x0, y0, size)
            if size < 1 || size > obj.maxSize
                return
            end
            
            for depth = 1:obj.maxDepth
                if mod(depth, 2) == 1
                    % Plot the current level
                    hold on
                    for i = 1:size
                        plot([x0 + (i - 1) * size / obj.maxSize, x0 + (i - 1) * size / obj.maxSize], ...
                            [y0, y0 + size / obj.maxSize], 'LineWidth', 2);
                    end
                    hold off
                else
                    % Recursively generate the next level
                    for i = 1:obj.minSize:obj.maxSize
                        if i + size <= obj.maxSize
                            plotFractal(obj, x0 + (i - 1) * size / obj.maxSize, y0 + size / obj.maxSize, size);
                        end
                    end
                end
                
                % Update the current level's size and position
                size = size / 3;
                x0 = x0 + size / obj.maxSize;
            end
        end
    end
end

% Main script
if nargout == 0
    maxDepth = 5;
    minSize = 1;
    maxSize = 100;
    
    generator = FractalGenerator(maxDepth, minSize, maxSize);
    generator.plotFractal(0, 0, maxSize);
else
    % Call the main function if this script is being called from another file
    maxDepth = varargin{1};
    minSize = varargin{2};
    maxSize = varargin{3};
    
    generator = FractalGenerator(maxDepth, minSize, maxSize);
    generator.plotFractal(0, 0, maxSize);
end