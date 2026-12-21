% Hangman Game
% Author: [Your Name]

word = 'hello'; % The word to be guessed
guessed_word = repmat('_', 1, length(word)); % Initialize guessed word as underscores
attempts_left = 6; % Number of attempts left
letters_guessed = ''; % Letters already guessed

while attempts_left > 0 && any(guessed_word == '_')
    % Display current state of the game
    fprintf('Word: %s\n', guessed_word);
    fprintf('Attempts Left: %d\n', attempts_left);
    fprintf('Letters Guessed: %s\n', letters_guessed);

    % Ask user for a guess
    letter = input('Enter your next guess (or "quit" to stop): ', 's');

    if strcmp(letter, 'quit')
        break;
    end

    % Check if the guessed letter is in the word
    if any(word == letter)
        % Update guessed_word and letters_guessed
        indices = find(ismember(word, letter));
        for i = 1:length(indices)
            guessed_word(indices(i)) = letter;
        end
        letters_guessed = [letters_guessed, letter];
    else
        attempts_left = attempts_left - 1;
    end

    % Check if the word has been fully guessed
    if ~any(guessed_word == '_')
        fprintf('Congratulations! You guessed the word.\n');
        break;
    elseif attempts_left == 0
        fprintf('Game Over! The word was "%s".\n', word);
    end
end

if attempts_left > 0
    fprintf('Thanks for playing! Would you like to play again? (y/n)\n');
    response = input('', 's');
    if strcmp(response, 'y')
        % Start a new game
        word = 'hello';
        guessed_word = repmat('_', 1, length(word));
        attempts_left = 6;
        letters_guessed = '';
        while attempts_left > 0 && any(guessed_word == '_')
            % ...
        end
    end
end