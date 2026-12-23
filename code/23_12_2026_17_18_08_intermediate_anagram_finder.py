def is_anagram(word1, word2):
    """Check if two words are anagrams"""
    return sorted(word1.lower()) == sorted(word2.lower())

def find_anagrams(words, target_word):
    """Find all anagrams of a given word in a list of words"""
    anagrams = []
    for word in words:
        if is_anagram(target_word, word) and word != target_word:
            anagrams.append(word)
    return anagrams

import random
import string
import itertools

def generate_random_words(num_words, length):
    """Generate a specified number of random words of a given length"""
    words = []
    for _ in range(num_words):
        word = ''.join(random.choice(string.ascii_lowercase) for _ in range(length))
        words.append(word)
    return words

if __name__ == '__main__':
    target_word = "listen"
    num_anagrams = 5
    random_length = 6
    words = generate_random_words(num_anagrams, random_length)

    anagram_words = find_anagrams(words, target_word)
    print("Anagrams of '{}' are:".format(target_word))
    for word in anagram_words:
        print(word)