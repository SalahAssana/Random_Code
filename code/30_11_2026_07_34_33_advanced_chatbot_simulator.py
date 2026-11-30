import re
import nltk
from nltk.stem import WordNetLemmatizer
nltk.download('wordnet')
nltk.download('punkt')

class Chatbot:
    def __init__(self):
        self.intents = {
            "greeting": {"patterns": ["hello", "hi", "hey"], "responses": ["Hello!", "Hi there!", "Hey!"]},
            "goodbye": {"patterns": ["goodbye", "see you later", "cya"], "responses": ["Goodbye!", "See you later!", "Cya!"]},
            "thanks": {"patterns": ["thank you", "thanks a lot", "thx"], "responses": ["You're welcome!", "No problem!", "Thanks for asking!"]}
        }
        self.lemmatizer = WordNetLemmatizer()

    def clean_text(self, text):
        text = re.sub(r"[^a-zA-Z]", " ", text).lower()
        return self.lemmatizer.lemmatize(text)

    def recognize_intent(self, text):
        for intent, patterns in self.intents.items():
            if any(re.match(pattern, text) for pattern in patterns):
                return intent
        return None

    def respond(self, text):
        intent = self.recognize_intent(text)
        if intent:
            responses = self.intents[intent]["responses"]
            return random.choice(responses)
        else:
            return "I didn't understand that. Can you rephrase?"

def main():
    chatbot = Chatbot()
    while True:
        user_input = input("User: ")
        response = chatbot.respond(user_input)
        print(f"Chatbot: {response}")

if __name__ == '__main__':
    main()