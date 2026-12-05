import tensorflow as tf
from tensorflow.keras.preprocessing.image import ImageDataGenerator
from tensorflow.keras.applications import VGG16
from tensorflow.keras.models import Model
from tensorflow.keras.layers import Dense, GlobalAveragePooling2D
from sklearn.metrics import accuracy_score
import numpy as np
import os

# Define constants
NUM_CLASSES = 10
BATCH_SIZE = 32
EPOCHS = 20

# Load the VGG16 model and freeze its layers
base_model = VGG16(weights='imagenet', include_top=False, input_shape=(224, 224, 3))
x = base_model.output
x = GlobalAveragePooling2D()(x)
x = Dense(1024, activation='relu')(x)
x = Dense(NUM_CLASSES, activation='softmax')(x)

model = Model(inputs=base_model.input, outputs=x)

# Freeze the VGG16 layers
for layer in model.layers[:15]:
    layer.trainable = False

# Compile the model
model.compile(optimizer='adam', loss='categorical_crossentropy', metrics=['accuracy'])

# Define data generators for training and validation sets
train_datagen = ImageDataGenerator(rescale=1./255)
validation_datagen = ImageDataGenerator(rescale=1./255)

train_generator = train_datagen.flow_from_directory('path/to/train/directory/', target_size=(224, 224), batch_size=BATCH_SIZE, class_mode='categorical')
validation_generator = validation_datagen.flow_from_directory('path/to/validation/directory/', target_size=(224, 224), batch_size=BATCH_SIZE, class_mode='categorical')

# Train the model
history = model.fit(train_generator, epochs=EPOCHS, validation_data=validation_generator)

# Evaluate the model
y_pred = model.predict(validation_generator)
y_pred_class = np.argmax(y_pred, axis=1)
y_true = validation_generator.classes
accuracy = accuracy_score(y_true, y_pred_class)
print(f'Accuracy: {accuracy:.3f}')

if __name__ == '__main__':