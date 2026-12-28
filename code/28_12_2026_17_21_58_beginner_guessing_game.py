import random

# Initialize the number of attempts allowed for each difficulty level
attempts = [5, 3, 2]

# Define the possible difficulty levels (easy, medium, hard)
difficulty_levels = ['Easy', 'Medium', 'Hard']

# Generate a random number for the current difficulty level
def generate_number(difficulty):
    if difficulty == 'Easy':
        return random.randint(1, 10)
    elif difficulty == 'Medium':
        return random.randint(11, 50)
    else:
        return random.randint(51, 100)

# Game loop: ask user to guess the number until they get it right or run out of attempts
def play_game():
    for difficulty in difficulty_levels:
        print(f"\n{difficulty} level. You have {attempts[difficulty_levels.index(difficulty)]} attempts.")
        number_to_guess = generate_number(difficulty)
        attempts_left = attempts[difficulty_levels.index(difficulty)]
        while attempts_left > 0:
            guess = int(input("Guess the number: "))
            if guess == number_to_guess:
                print(f"Congratulations! You guessed the number ({number_to_guess}) correctly.")
                return
            else:
                attempts_left -= 1
                print(f"Incorrect. You have {attempts_left} attempts left.\n")
        print(f"You ran out of attempts for the {difficulty} level. Better luck next time!")

# Run the game when the script is executed directly (i.e., not imported as a module)
if __name__ == '__main__':
    play_game()