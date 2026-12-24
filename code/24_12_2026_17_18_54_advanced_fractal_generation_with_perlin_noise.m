% Fractal Generation with Perlin Noise
%
% Advanced MATLAB script demonstrating fractal generation using Perlin noise algorithm
%

classdef PerlinNoise
    properties
        scale = 1;
        persistence = 0.5;
        octaves = 6;
    end
    
    methods
        function obj = PerlinNoise(scale, persistence, octaves)
            if nargin > 0
                obj.scale = scale;
            end
            if nargin > 1
                obj.persistence = persistence;
            end
            if nargin > 2
                obj.octaves = octaves;
            end
        end
        
        function noise = generateNoise(x, y, scale)
            % Calculate the gradient vectors for the 8 corners of the cube
            hash1 = uint32((uint32(x) * 1664525 + uint32(y) * 1013904223) mod 2^32);
            hash2 = uint32((uint32(x) * 1664525 + uint32(y) * 1013904223 + 1) mod 2^32);
            
            % Calculate the noise values for the 8 corners
            v1 = (double(hash1) & 0x0000FFFF) / 65535.0;
            v2 = double((hash1 >> 16) & 0xFFFF) / 65535.0;
            v3 = double((hash1 >> 32)) / 65535.0;
            v4 = (double(hash2) & 0x0000FFFF) / 65535.0;
            v5 = double((hash2 >> 16) & 0xFFFF) / 65535.0;
            v6 = double((hash2 >> 32)) / 65535.0;
            
            % Calculate the interpolated noise value
            noise = (v1 * (1 - x) + v4 * x) * (1 - y) + (v2 * (1 - x) + v5 * x) * y;
            noise = noise + (v3 * (1 - x) + v6 * x) * (1 - y);
        end
    end
end

classdef FractalGenerator
    properties
        noise
        scale
        persistence
        octaves
    end
    
    methods
        function obj = FractalGenerator(noise, scale, persistence, octaves)
            if nargin > 0
                obj.noise = PerlinNoise();
                obj.scale = scale;
                obj.persistence = persistence;
                obj.octaves = octaves;
            end
        end
        
        function img = generateFractal(xMin, xMax, yMin, yMax, resolution)
            % Create a grid of points for the fractal generation
            [x, y] = meshgrid(linspace(xMin, xMax, resolution), linspace(yMin, yMax, resolution));
            
            % Initialize the output image with zeros
            img = zeros(resolution, resolution);
            
            % Generate the fractal noise values at each point
            for i = 1:resolution
                for j = 1:resolution
                    xVal = (x(i, j) - xMin) / (xMax - xMin);
                    yVal = (y(i, j) - yMin) / (yMax - yMin);
                    noiseValue = obj.noise.generateNoise(xVal * obj.scale, yVal * obj.scale, 1);
                    
                    % Calculate the fractal value based on the Perlin noise and persistence
                    fractalValue = noiseValue;
                    for k = 2:obj.octaves
                        fractalValue = fractalValue * (1 - obj.persistence) + noiseValue * obj.persistence;
                        noiseValue = obj.noise.generateNoise(xVal * obj.scale, yVal * obj.scale, 1);
                    end
                    
                    % Map the fractal value to a grayscale color
                    img(i, j) = fractalValue * 255;
                end
            end
        end
    end
end

% Main script for generating and displaying the fractal
function main()
    % Create an instance of the FractalGenerator class with default values
    generator = FractalGenerator();
    
    % Generate a fractal image with specified resolution, scale, persistence, and octaves
    img = generator.generateFractal(-1.5, 1.5, -1.5, 1.5, 512);
    
    % Display the generated fractal image using imshow
    imshow(img, []);
end

main();