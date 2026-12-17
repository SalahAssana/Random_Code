# Guessing Game
import random

def main():
    # Set the range of numbers for the game
    min_num = 1
    max_num = 100
    
    # Generate a random number within the range
    target_number = random.randint(min_num, max_num)
    
    # Initialize the number of attempts to 0
    attempts = 0
    
    print("Welcome to the Guessing Game!")
    print(f"I'm thinking of a number between {min_num} and {max_num}.")
    
    while True:
        # Ask the user for their guess
        user_guess = int(input("Enter your guess: "))
        
        # Check if the user's guess is correct
        if user_guess == target_number:
            print(f"Congratulations! You guessed the number in {attempts} attempts.")
            break
        
        # If the user's guess is not correct, give a hint
        elif user_guess < target_number:
            print("Your guess is too low. Try again!")
        else:
            print("Your guess is too high. Try again!")
        
        # Increment the number of attempts
        attempts += 1

if __name__ == '__main__':
    main()