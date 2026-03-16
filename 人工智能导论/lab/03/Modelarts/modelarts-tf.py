import numpy as np
import tensorflow as tf
import argparse
from tensorflow.keras import backend as K
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Dense, Conv2D
from tensorflow.keras.layers import Dropout, MaxPooling2D, Flatten
from tensorflow.keras.optimizers import Adam
from tensorflow.keras.utils import to_categorical

parser = argparse.ArgumentParser()
parser.add_argument('--data_url', default=None, help='test')
arg = parser.parse_args()

def build_model(lr):
    model = Sequential()
    #补充模型
    # First Convolutional Layer
    model.add(Conv2D(32, (3, 3), activation='relu', input_shape=(None, None, 1)))
    # Second Convolutional Layer
    model.add(Conv2D(64, (3, 3), activation='relu'))
    # Max Pooling Layer
    model.add(MaxPooling2D(pool_size=(2, 2)))
    # Dropout layer
    model.add(Dropout(0.25))
    # Flatten Layer
    model.add(Flatten())
    # Dense Layer
    model.add(Dense(128, activation='relu'))
    # Dropout layer
    model.add(Dropout(0.5))
    # Output Layer
    model.add(Dense(10, activation='softmax'))

    # Compile the model
    optimizer = Adam(learning_rate=lr)

    model.compile(loss='categorical_crossentropy', optimizer=optimizer, metrics=['accuracy'])
    return model

seed = 7
np.random.seed(seed)

dateset_path = arg.data_url
f = np.load(dateset_path)
X_train, y_train = f['x_train'], f['y_train']
X_test, y_test = f['x_test'], f['y_test']

X_train = K.expand_dims(X_train, -1)
X_test = K.expand_dims(X_test, -1)
X_train = X_train / 255
X_test = X_test / 255

y_train = tf.convert_to_tensor(to_categorical(y_train))
y_test = tf.convert_to_tensor(to_categorical(y_test))
num_classes = y_test.shape[1]

model = build_model(lr=1)
model.fit(X_train, y_train, validation_data=(X_test, y_test), epochs=100, batch_size=200, verbose=2, steps_per_epoch=1)
scores = model.evaluate(X_test, y_test, verbose=0)
print("Baseline Error: %.2f%%" % (100 - scores[1] * 100))
