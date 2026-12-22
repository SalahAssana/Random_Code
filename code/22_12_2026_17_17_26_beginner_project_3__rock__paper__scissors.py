import random

# List of options for rock, paper, scissors game
options = ['rock', 'paper', 'scissors']

def get_computer_choice():
    # Generate a random number and use it to select the computer's choice
    return random.choice(options)

def get_user_choice():
    # Ask user for their choice and validate input
    while True:
        user_input = input("Enter your choice (rock, paper, or scissors): ")
        if user_input.lower() in options:
            return user_input.lower()
        print("Invalid input. Please try again.")

def determine_winner(user_choice, computer_choice):
    # Determine the winner based on game rules
    if user_choice == computer_choice:
        return 'Tie'
    elif (user_choice == 'rock' and computer_choice == 'scissors') or \
         (user_choice == 'paper' and computer_choice == 'rock') or \
         (user_choice == 'scissors' and computer_choice == 'paper'):
        return 'User'
    else:
        return 'Computer'

def play_game():
    # Main game loop
    while True:
        computer_choice = get_computer_choice()
        user_choice = get_user_choice()
        winner = determine_winner(user_choice, computer_choice)
        print(f"Computer chose {computer_choice}.")
        print(f"You chose {user_choice}.")
        if winner == 'Tie':
            print("It's a tie!")
        elif winner == 'User':
            print("You win!")
        else:
            print("Computer wins!")

if __name__ == '__main__':
    play_game()