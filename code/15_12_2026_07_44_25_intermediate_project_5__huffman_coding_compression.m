% Project 5: Huffman Coding Compression
% Author: Your Name

function huffman_code = project5_huffman_compression(text_data)
    % Step 1: Calculate frequency of each character in the text data
    freq = zeros(256, 1);
    for i = 1:length(text_data)
        freq(double(text_data(i))) = freq(double(text_data(i))) + 1;
    end
    
    % Step 2: Build a priority queue based on the frequency of characters
    pq = [];
    for i = 0:255
        if freq(i) > 0
            pq = [pq; struct('freq', freq(i), 'char', char(i))];
        end
    end
    
    while length(pq) > 1
        % Step 3: Extract the two nodes with the lowest frequencies from the priority queue
        node1 = min(pq, [], 'first');
        pq(node1 == []) = [];
        node2 = min(pq, [], 'first');
        pq(node2 == []) = [];
        
        % Step 4: Create a new internal node with the combined frequency and characters of the two extracted nodes
        new_node.freq = node1.freq + node2.freq;
        new_node.char = '';
        for i = 1:length(node1.char)
            new_node.char = [new_node.char, node1.char(i)];
        end
        for i = 1:length(node2.char)
            new_node.char = [new_node.char, node2.char(i)];
        end
        
        % Step 5: Insert the new internal node into the priority queue
        pq = [pq; struct('freq', new_node.freq, 'char', new_node.char)];
    end
    
    % Step 6: Create a Huffman code tree based on the priority queue
    root = [];
    for i = 1:length(pq)
        if length(pq{i}.char) == 1
            root = [root; pq{i}];
        else
            left = find(strcmp(pq, pq{i}.char(1)));
            right = find(strcmp(pq, pq{i}.char(end)));
            root = [root; struct('freq', pq{i}.freq, 'left', root(left), 'right', root(right))];
        end
    end
    
    % Step 7: Traverse the Huffman code tree to generate a Huffman code for each character in the text data
    huffman_code = '';
    current = root;
    for i = 1:length(text_data)
        if strcmp(current.char, '')
            if current.left.freq > 0
                current = current.left;
                huffman_code = [huffman_code, '0'];
            else
                current = current.right;
                huffman_code = [huffman_code, '1'];
            end
        else
            break
        end
    end
    
    % Step 8: Compress the text data using the Huffman code
    compressed_data = '';
    for i = 1:length(text_data)
        compressed_data = [compressed_data, huffman_code(double(text_data(i))+1)];
    end
    
    % Step 9: Decompress the compressed data using the Huffman code
    decompressed_data = '';
    current = root;
    temp = '';
    for i = 1:length(compressed_data)
        if strcmp(current.char, '')
            if current.left.freq > 0
                current = current.left;
                temp = [temp, '0'];
            else
                current = current.right;
                temp = [temp, '1'];
            end
        else
            decompressed_data = [decompressed_data, char(current.char)];
            current = root;
            temp = '';
        end
    end
    
    % Output the compressed and decompressed data
    fprintf('Compressed Data: %s\n', compressed_data);
    fprintf('Decompressed Data: %s\n', decompressed_data);
    
end

% Test the project with some sample text data
text_data = 'Hello World! This is a test.';