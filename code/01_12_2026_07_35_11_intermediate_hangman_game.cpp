#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

struct Hangman {
    string word;
    vector<char> guessedLetters;
    int mistakes;
};

void printHangman(Hangman& hangman) {
    int blanks = 0;
    for (char c : hangman.word) {
        if (find(hangman.guessedLetters.begin(), hangman.guessedLetters.end(), tolower(c)) == hangman.guessedLetters.end()) {
            cout << "_ ";
            blanks++;
        } else {
            cout << c << " ";
        }
    }
    for (int i = 0; i < hangman.mistakes; i++) {
        cout << "|";
    }
    cout << endl;
}

bool guessLetter(Hangman& hangman, char letter) {
    bool correctGuess = false;
    for (char c : hangman.word) {
        if (tolower(c) == tolower(letter)) {
            hangman.guessedLetters.push_back(c);
            correctGuess = true;
        }
    }
    if (!correctGuess) {
        hangman.mistakes++;
    }
    return correctGuess;
}

void playHangman() {
    srand(time(0));
    Hangman hangman;
    hangman.word = "caterpillar";
    hangman.guessedLetters.clear();
    hangman.mistakes = 0;

    cout << "Welcome to Hangman!" << endl;
    printHangman(hangman);

    while (hangman.mistakes < 6) {
        char letter;
        cin >> letter;
        if (guessLetter(hangman, letter)) {
            printHangman(hangman);
            if (all_of(hangman.word.begin(), hangman.word.end(), [&](char c){ return find(hangman.guessedLetters.begin(), hangman.guessedLetters.end(), tolower(c)) != hangman.guessedLetters.end(); })) {
                cout << "Congratulations, you won!" << endl;
                break;
            }
        } else {
            printHangman(hangman);
            cout << "Incorrect guess. You have " << (6 - hangman.mistakes) << " chances left." << endl;
        }
    }

    if (hangman.mistakes == 6) {
        cout << "Game over! The word was " << hangman.word << "." << endl;
    }
}

int main() {
    playHangman();
    return 0;
}