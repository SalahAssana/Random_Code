% Neural Network for MNIST Dataset
% Author: Your Name

classdef NeuralNetwork < handle
    properties
        layers
        weights
        biases
    end
    
    methods
        function obj = NeuralNetwork(layers)
            obj.layers = layers;
            obj.weights = cell(1, numel(layers) - 1);
            obj.biases = cell(1, numel(layers) - 1);
        end
        
        function y = predict(obj, X)
            for i = 1:numel(obj.layers) - 1
                z = X * obj.weights{i} + obj.biases{i};
                X = sigmoid(z);
            end
            y = X;
        end
        
        function [weights, biases] = train(obj, X_train, Y_train, epochs)
            for i = 1:epochs
                for j = 1:numel(obj.layers) - 1
                    weights{j} = (X_train' * (sigmoid(X_train * obj.weights{j} + obj.biases{j}) - Y_train)) / size(X_train, 2);
                    biases{j} = mean(sigmoid(X_train * obj.weights{j} + obj.biases{j}) - Y_train, 2);
                end
            end
        end
        
        function sigmoid = calculate_sigmoid(z)
            sigmoid = 1 ./ (1 + exp(-z));
        end
    end
end

layers = [784 256 10];
nn = NeuralNetwork(layers);

X_train = loadMNIST('train-images-idx3-ubyte', 'train-labels-idx1-ubyte');
X_test = loadMNIST('t10k-images-idx3-ubyte', 't10k-labels-idx1-ubyte');

[weights, biases] = nn.train(X_train(:, 1:end - 1), X_train(:, end), 1000);
y_pred = nn.predict(X_test(:, 1:end - 1));

figure;
histogram(y_pred(:) > 0.5);
xlabel('Predicted Class');
ylabel('Frequency');

function [X, Y] = loadMNIST(image_file, label_file)
    file_id = fopen(image_file, 'r', 'b');
    image_count = fread(file_id, 1, 'uint16');
    num_rows = fread(file_id, 1, 'uint8');
    num_cols = fread(file_id, 1, 'uint8');
    
    X = zeros(image_count * num_rows * num_cols, 1);
    for i = 1:image_count
        image_data = fread(file_id, [num_rows * num_cols], 'uchar');
        X((i - 1) * num_rows * num_cols + 1:i * num_rows * num_cols) = reshape(image_data, [], 1);
    end
    
    fclose(file_id);
    
    file_id = fopen(label_file, 'r', 'b');
    Y = fread(file_id, image_count, 'uint8');
    fclose(file_id);
end