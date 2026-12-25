import cv2
import numpy as np
from scipy import ndimage

class ImageProcessor:
    def __init__(self, image_path):
        self.image = cv2.imread(image_path)
        self.gray_image = None
        self.binary_image = None

    def convert_to_gray(self):
        self.gray_image = cv2.cvtColor(self.image, cv2.COLOR_BGR2GRAY)

    def apply_blur(self):
        self.gray_image = ndimage.gaussian_filter(self.gray_image, sigma=1)

    def thresholding(self, thresh_value):
        self.binary_image = cv2.threshold(self.gray_image, thresh_value, 255, cv2.THRESH_BINARY)[1]

    def display_images(self):
        cv2.imshow('Original', self.image)
        cv2.imshow('Gray', self.gray_image)
        cv2.imshow('Binary', self.binary_image)
        cv2.waitKey(0)
        cv2.destroyAllWindows()

if __name__ == '__main__':
    processor = ImageProcessor('image.jpg')
    processor.convert_to_gray()
    processor.apply_blur()
    processor.thresholding(thresh_value=127)
    processor.display_images()