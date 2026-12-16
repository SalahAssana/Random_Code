def get_permutations(string):
    # Base case: If string is of length 1, return set containing itself
    if len(string) == 1:
        return {string}

    permutations = set()
    for i in range(len(string)):
        current_char = string[i]
        remaining_chars = string[:i] + string[i+1:]
        for p in get_permutations(remaining_chars):
            # Add the current character to each permutation
            permutations.add(current_char + p)
    return permutations

def is_anagram(word, target):
    # Convert both words to lowercase and sort them
    word = sorted(word.lower())
    target = sorted(target.lower())

    # Compare the two lists of characters
    return word == target

def find_anagrams(word):
    # Generate all possible permutations of the input word
    permutations = get_permutations(word)

    # Filter out permutations that are not anagrams
    anagrams = [p for p in permutations if is_anagram(p, word)]

    return anagrams

if __name__ == '__main__':
    target_word = "listen"
    all_anagrams = find_anagrams(target_word)
    print("Anagrams of '{}' are: {}".format(target_word, ', '.join(all_anagrams)))