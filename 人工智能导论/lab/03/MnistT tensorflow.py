import os
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers, optimizers, datasets
from matplotlib import pyplot as plt
import numpy as np

# 从MNIST数据集中加载训练和测试数据
(x_train_raw, y_train_raw), (x_test_raw, y_test_raw) = datasets.mnist.load_data()

# 打印训练数据的第一个标签
print(y_train_raw[0])
# 打印训练数据和测试数据的形状
print(x_train_raw.shape, y_train_raw.shape)
print(x_test_raw.shape, y_test_raw.shape)

# 将分类标签变为onehot编码
num_classes = 10
y_train = keras.utils.to_categorical(y_train_raw, num_classes)
y_test = keras.utils.to_categorical(y_test_raw, num_classes)
# 打印转换后的第一个标签
print(y_train[0])

# 可视化前9张训练图像
plt.figure()
for i in range(9):
    plt.subplot(3,3,i+1)
    plt.imshow(x_train_raw[i])
plt.axis('off')
plt.show()

# 将28*28的图像展开成784*1的向量
x_train = x_train_raw.reshape(60000, 784)
x_test = x_test_raw.reshape(10000, 784)

# 将图像像素值归一化
# 把[0,255]范围内的图像像素点归一化到0到1的范围内
x_train = x_train.astype('float32')/255
x_test = x_test.astype('float32')/255

model = keras.Sequential()  # 创建网络序列

## 添加第一层卷积层和池化层
model.add(keras.layers.Conv2D(32, kernel_size=(3, 3), activation='relu', input_shape=(28, 28, 1)))
model.add(keras.layers.MaxPooling2D(pool_size=(2, 2)))

## 添加第二层卷积层和池化层
model.add(keras.layers.Conv2D(64, kernel_size=(3, 3), activation='relu'))
model.add(keras.layers.MaxPooling2D(pool_size=(2, 2)))

## 添加dropout层
model.add(keras.layers.Dropout(0.25))
model.add(keras.layers.Flatten())

## 添加两层全连接层
model.add(keras.layers.Dense(128, activation='relu'))
model.add(keras.layers.Dropout(0.5))
model.add(keras.layers.Dense(num_classes, activation='softmax'))

# 将数据扩充维度，以适应CNN模型
X_train=x_train.reshape(60000,28,28,1)
X_test=x_test.reshape(10000,28,28,1)

# 编译模型，指定优化器、损失函数和评估指标
model.compile(optimizer= tf.keras.optimizers.Adam(learning_rate=0.001),loss="categorical_crossentropy",metrics=['accuracy'])
# 训练模型
model.fit(x=X_train,y=y_train,epochs=5,batch_size=512)

# 在测试集上评估模型
test_loss,test_acc=model.evaluate(x=X_test,y=y_test)
print("Test Accuracy %.2f"%test_acc)

# 保存模型到文件
model.save('final_CNN_model.h5')

# 加载已保存的模型
from tensorflow.keras.models import load_model
new_model = load_model('final_CNN_model.h5')
# 打印模型摘要
new_model.summary()

# 测试集输出结果可视化
import matplotlib.pyplot as plt
%matplotlib inline

def res_Visual(n):
    final_opt_a = new_model.predict_classes(X_test[0:n])  # 通过模型预测测试集

    fig, ax = plt.subplots(nrows=int(n / 5), ncols=5)
    ax = ax.flatten()
    print('前{}张图片预测结果为：'.format(n))
    for i in range(n):
        print(final_opt_a[i], end=',')
        if int((i + 1) % 5) == 0:
            print('\t')
        # 图片可视化展示
        img = X_test[i].reshape((28, 28))  # 读取每行数据，格式为Ndarry
        plt.axis("off")
        ax[i].imshow(img, cmap='Greys', interpolation='nearest')  # 可视化
        ax[i].axis("off")
    print('测试集前{}张图片为：'.format(n))

res_Visual(20)