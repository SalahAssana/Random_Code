import nltk
from nltk.stem import WordNetLemmatizer
import pickle
import numpy as np
import tflearn
from tflearn.layers.conv import conv_1d, max_pool_1d
from tflearn.layers.core import dropout, fully_connected
from tflearn.layers.recurrent import lstm
from tflearn.data_utils import to_categorical

# Download the required NLTK data
nltk.download('wordnet')

lemmatizer = WordNetLemmatizer()

with open("train_data.pickle", "rb") as f:
    train_data = pickle.load(f)

train_chars, train_intents = train_data["chars"], train_data["intents"]

def tokenize_and_lemmatize(text):
    text = text.lower()
    tokens = nltk.word_tokenize(text)
    tokens = [lemmatizer.lemmatize(token) for token in tokens]
    return tokens

train_chars = [tokenize_and_lemmatize(sentence) for sentence in train_chars]

# Define the model architecture
model = tflearn.input_data(shape=[None, 1000])
model = conv_1d(model, 32, filter_size=3, activation="relu")
model = max_pool_1d(model, 2)
model = dropout(model, 0.5)
model = lstm(model, 64, dropout_keep=0.8)
model = fully_connected(model, 128, activation="relu", weights_init="identity")
model = dropout(model, 0.5)
model = fully_connected(model, len(set([intent for sentences in train_intents for intent in sentences])), 
                         activation="softmax")
model = tflearn.DensitySoftmax()
model.compile(tflearn.optimizers.Adam(), loss="categorical_crossentropy", metrics=["accuracy"])

# Train the model
model.fit(train_chars, to_categorical([intents for sentences in train_intents for intents in sentences]), epochs=100)

def bag_of_words(text):
    text = text.lower()
    tokens = nltk.word_tokenize(text)
    tokens = [lemmatizer.lemmatize(token) for token in tokens]
    return np.array([1 if token in tokens else 0 for token in train_chars[0]])

# Define the response function
def respond(input_text):
    prediction = model.predict(bag_of_words(input_text))
    predicted_intent = np.argmax(prediction)
    intents = [sentence for sentences in train_intents for sentence in sentences]
    return f"Intent: {intents[predicted_intent]}"

if __name__ == '__main__':
    while True:
        input_text = input("You: ")
        response = respond(input_text)
        print(f"Chatbot: {response}")