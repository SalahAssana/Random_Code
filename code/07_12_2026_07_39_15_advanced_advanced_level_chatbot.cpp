#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <random>

// Advanced-Level Chatbot
class Chatbot {
public:
    // Constructor to initialize chatbot's knowledge base and user interaction
    Chatbot(const std::vector<std::pair<std::string, std::vector<std::string>>>& knowledgeBase,
             const std::vector<std::pair<std::string, std::string>>& userInteraction) : 
        knowledgeBase(knowledgeBase), userInteraction(userInteraction) {}

    // Function to respond to user's query based on the input
    std::string respond(const std::string& input) {
        // Tokenize the input into words and phrases
        std::vector<std::string> tokens;
        for (const auto& word : split(input, " ")) {
            tokens.push_back(word);
        }

        // Check if the user's query matches any known response
        for (const auto& pair : knowledgeBase) {
            if (std::count(tokens.begin(), tokens.end(), pair.first) > 0) {
                return randomResponse(pair.second);
            }
        }

        // If no match found, use user interaction to generate a response
        for (const auto& pair : userInteraction) {
            if (std::count(tokens.begin(), tokens.end(), pair.first) > 0) {
                return pair.second;
            }
        }

        // If still no response found, return a default message
        return "I didn't quite understand that. Can you rephrase?";
    }

private:
    // Function to split input string into words and phrases
    std::vector<std::string> split(const std::string& input, const std::string& delimiter) {
        std::vector<std::string> tokens;
        size_t pos = 0;
        while ((pos = input.find(delimiter)) != std::string::npos) {
            tokens.push_back(input.substr(0, pos));
            input.erase(0, pos + delimiter.length());
        }
        tokens.push_back(input);
        return tokens;
    }

    // Function to randomly select a response from a given set of responses
    std::string randomResponse(const std::vector<std::string>& responses) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> dis(0, responses.size() - 1);

        return responses[dis(gen)];
    }

    // Data structure to store the chatbot's knowledge base
    const std::vector<std::pair<std::string, std::vector<std::string>>>& knowledgeBase;

    // Data structure to store user interaction patterns
    const std::vector<std::pair<std::string, std::string>>& userInteraction;
};

// Main function for testing the chatbot
int main() {
    // Define the chatbot's knowledge base and user interaction
    std::vector<std::pair<std::string, std::vector<std::string>>> knowledgeBase = {{"hello", {"hi", "hey", "hello"}}, 
                                                                                  {"goodbye", {"bye", "see you later", "goodbye"}}};
    std::vector<std::pair<std::string, std::string>> userInteraction = {{"hello", "Hi there! How can I help?"}, 
                                                                         {"goodbye", "It was nice chatting with you. See you soon!"}};

    // Create an instance of the chatbot
    Chatbot chatbot(knowledgeBase, userInteraction);

    // Test the chatbot's responses for different inputs
    std::cout << chatbot.respond("hello") << std::endl;
    std::cout << chatbot.respond("goodbye") << std::endl;
    std::cout << chatbot.respond("hi") << std::endl;
    std::cout << chatbot.respond("see you later") << std::endl;

    return 0;
}