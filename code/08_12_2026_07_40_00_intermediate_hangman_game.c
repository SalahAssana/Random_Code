#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a word in the game
typedef struct {
    char *word;
    int length;
} Word;

// Function to generate a random word from a predefined list of words
Word* generateRandomWord(char **words, int numWords) {
    // Generate a random index between 0 and the number of words - 1
    int randomIndex = rand() % numWords;
    
    // Allocate memory for the word structure
    Word *wordStruct = (Word *)malloc(sizeof(Word));
    
    // Set the randomly chosen word in the structure
    wordStruct->word = words[randomIndex];
    wordStruct->length = strlen(words[randomIndex]);
    
    return wordStruct;
}

// Function to check if a guessed letter is correct or not
int checkGuess(char *word, char guess) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (word[i] == guess) {
            return 1; // Correct guess
        }
    }
    return 0; // Incorrect guess
}

// Function to draw the hangman diagram based on the number of incorrect guesses
void drawHangman(int incorrectGuesses) {
    printf(" _ _ _ _ _ _ \n");
    for (int i = 1; i <= incorrectGuesses; i++) {
        printf("|       |\n");
    }
}

// Function to play the hangman game
void playGame(char **words, int numWords) {
    Word *wordStruct = generateRandomWord(words, numWords);
    
    // Initialize variables for the game
    char guessedLetters[26];
    int incorrectGuesses = 0;
    int wordIndex = 0;
    
    printf("Welcome to Hangman! You have %d words to guess.\n", numWords);
    
    while (wordIndex < wordStruct->length) {
        // Draw the current state of the hangman diagram
        drawHangman(incorrectGuesses);
        
        // Ask the user for a guess
        char guess;
        printf("Enter your guess: ");
        scanf(" %c", &guess);
        
        // Check if the guessed letter is in the word
        int correct = checkGuess(wordStruct->word, guess);
        
        if (correct) {
            // Correct guess, print the letter and update the word index
            printf("%c\n", guess);
            for (int i = 0; i < strlen(wordStruct->word); i++) {
                if (wordStruct->word[i] == guess) {
                    printf("_");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        } else {
            // Incorrect guess, increment the number of incorrect guesses
            printf("Incorrect! You have %d tries left.\n", 6 - incorrectGuesses);
            incorrectGuesses++;
        }
        
        // Check if the game is over
        if (incorrectGuesses >= 6) {
            printf("Game Over! The word was '%s'.\n", wordStruct->word);
            break;
        } else if (wordIndex == wordStruct->length - 1) {
            printf("Congratulations! You guessed the word: %s.\n", wordStruct->word);
            break;
        }
    }
    
    // Free memory allocated for the word structure
    free(wordStruct);
}

int main() {
    char *words[] = {"apple", "banana", "cherry", "date", "elderberry"};
    int numWords = sizeof(words) / sizeof(words[0]);
    
    playGame(words, numWords);
    
    return 0;
}