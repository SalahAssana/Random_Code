import random

# Define the possible outcomes of a coin flip
outcomes = ['Heads', 'Tails']

# Function to simulate a single coin flip
def coin_flip():
    return random.choice(outcomes)

# Function to simulate multiple coin flips and record results
def coin_flips(num_flips):
    results = []
    for _ in range(num_flips):
        result = coin_flip()
        results.append(result)
    return results

# Main program
if __name__ == '__main__':
    num_flips = 1000  # Number of coin flips to simulate
    results = coin_flips(num_flips)

    # Print the results
    heads_count = results.count('Heads')
    tails_count = num_flips - heads_count

    print(f'Heads: {heads_count} ({(heads_count / num_flips) * 100:.2f}%)')
    print(f'Tails: {tails_count} ({(tails_count / num_flips) * 100:.2f}%)')