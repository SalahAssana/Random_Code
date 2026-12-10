# Project 3: Hangman Game

import random

word_list = ['apple', 'banana', 'cherry', 'date', 'elderberry']
chosen_word = random.choice(word_list)

display_word = ['_'] * len(chosen_word)
guessed_letters = []

print(f"Welcome to the Hangman game! You have to guess a word.")
print(" ".join(display_word))

while True:
    guess = input("Enter your guess (a single letter): ").lower()
    
    if len(guess) != 1 or not guess.isalpha():
        print("Invalid input. Please enter a single alphabetic character.")
        continue
    
    if guess in guessed_letters:
        print("You already guessed this letter!")
        continue
    
    guessed_letters.append(guess)
    
    if guess not in chosen_word:
        print(f"Incorrect! You have {6 - len(guessed_letters)} guesses left.")
    else:
        for i, letter in enumerate(chosen_word):
            if letter == guess:
                display_word[i] = guess
        
        if "_" not in display_word:
            print("Congratulations! You guessed the word correctly!")
            break
    
    print(" ".join(display_word))