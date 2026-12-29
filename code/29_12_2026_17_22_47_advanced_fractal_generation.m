% Fractal Generation using Recursive Algorithms and Visualization Techniques
%
% This program generates the Sierpinski Triangle fractal using recursive algorithms
% and visualization techniques.

classdef SierpinskiTriangleGenerator < handle
    properties
        depth
        size
    end
    
    methods
        function obj = SierpinskiTriangleGenerator(depth, size)
            obj.depth = depth;
            obj.size = size;
        end
        
        function plotFractal(obj)
            % Plot the initial triangle
            x1 = 0.25*obj.size;
            y1 = 0.5*obj.size;
            x2 = 0.75*obj.size;
            y2 = 0.5*obj.size;
            x3 = 0.5*obj.size;
            y3 = 0*obj.size;
            
            plot([x1, x2, x3, x1], [y1, y2, y3, y1], 'Color', 'blue');
            
            % Recursively generate the fractal
            if obj.depth > 0
                for i = 1:3
                    new_generator = SierpinskiTriangleGenerator(obj.depth-1, ...
                        floor(0.5*obj.size));
                    
                    x1 = (i == 1) ? x1 : ((i == 2) ? x2 : x3);
                    y1 = (i == 1) ? y1 : ((i == 2) ? y2 : y3);
                    
                    new_generator.plotFractal();
                    
                    plot([x1, x1+new_generator.size/4, ...
                        x1+new_generator.size/2, x1], [y1, y1+new_generator.size/4, ...
                        y1+new_generator.size/2, y1], 'Color', 'blue');
                end
            end
        end
    end
end

% Main script to generate and visualize the fractal
if nargin < 1 || nargin > 2
    error('Usage: main(depth, size)');
end

generator = SierpinskiTriangleGenerator(nargin-1, varargin{1});
generator.plotFractal();
```
