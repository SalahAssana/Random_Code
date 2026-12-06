import numpy as np
from PIL import Image
from sklearn.decomposition import PCA

class Filter:
    def __init__(self):
        self.name = "Default"

    def apply(self, image_array):
        raise NotImplementedError

class BlurFilter(Filter):
    def __init__(self):
        super().__init__()
        self.name = "Blur"

    def apply(self, image_array):
        return np.array([[0.25 * (x + 1) for x in range(256)] for _ in range(256)])

class SharpenFilter(Filter):
    def __init__(self):
        super().__init__()
        self.name = "Sharpen"

    def apply(self, image_array):
        sharpen_array = np.zeros_like(image_array)
        for i in range(1, len(image_array) - 1):
            for j in range(1, len(image_array[0]) - 1):
                pixel_value = (image_array[i-1][j-1] + 2*image_array[i][j] + image_array[i+1][j-1] +
                               image_array[i-1][j] + 4*image_array[i][j] + image_array[i+1][j] +
                               image_array[i-1][j+1] + 2*image_array[i][j+1] + image_array[i+1][j+1]) / 16
                sharpen_array[i][j] = pixel_value
        return sharpen_array

class EdgeDetectionFilter(Filter):
    def __init__(self):
        super().__init__()
        self.name = "Edge Detection"

    def apply(self, image_array):
        gradient_x = np.zeros_like(image_array)
        gradient_y = np.zeros_like(image_array)

        for i in range(1, len(image_array) - 1):
            for j in range(1, len(image_array[0]) - 1):
                pixel_value_x = (image_array[i-1][j] + 2*image_array[i][j] + image_array[i+1][j] -
                                 image_array[i-1][j-1] - image_array[i][j-1] - image_array[i+1][j-1])
                pixel_value_y = (image_array[i][j-1] + 2*image_array[i][j] + image_array[i][j+1] -
                                 image_array[i-1][j-1] - image_array[i-1][j] - image_array[i-1][j+1])
                gradient_x[i][j] = pixel_value_x
                gradient_y[i][j] = pixel_value_y

        return np.sqrt(gradient_x**2 + gradient_y**2)

class PCAFilter(Filter):
    def __init__(self, num_components):
        super().__init__()
        self.num_components = num_components

    def apply(self, image_array):
        pca = PCA(n_components=self.num_components)
        reduced_image = pca.fit_transform(image_array.reshape(-1, 3)).reshape((256, 256, 3))
        return reduced_image

class ImageProcessor:
    def __init__(self):
        self.filters = [BlurFilter(), SharpenFilter(), EdgeDetectionFilter()]

    def apply_filters(self, image_array):
        processed_image = image_array
        for filter in self.filters:
            processed_image = np.dstack((processed_image[0], filter.apply(processed_image[1]), processed_image[2]))
        return processed_image

def main():
    if __name__ == '__main__':
        image_processor = ImageProcessor()
        original_image = np.array(Image.open('original.jpg'))
        processed_image = image_processor.apply_filters(original_image)
        filtered_image = Image.fromarray(np.uint8(processed_image))
        filtered_image.save('filtered.jpg')

if __name__ == '__main__':
    main()