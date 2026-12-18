#include <iostream>
#include <opencv2/opencv.hpp>

// Forward declaration of classes
class ImageProcessor;
class Filter;

// Base class for image filters
class Filter {
public:
    virtual cv::Mat applyFilter(const cv::Mat& input) const = 0;
};

// Class to apply grayscale filter
class Grayscale : public Filter {
public:
    cv::Mat applyFilter(const cv::Mat& input) const override {
        cv::Mat output(input.size(), CV_8UC1);
        for (int i = 0; i < input.rows; ++i) {
            for (int j = 0; j < input.cols; ++j) {
                float gray = (input.at<cv::Vec3b>(i, j)[0] + input.at<cv::Vec3b>(i, j)[1] + input.at<cv::Vec3b>(i, j)[2]) / 3.0f;
                output.at<uchar>(i, j) = static_cast<uchar>(gray);
            }
        }
        return output;
    }
};

// Class to apply blur filter
class Blur : public Filter {
public:
    cv::Mat applyFilter(const cv::Mat& input) const override {
        cv::Mat output(input.size(), CV_8UC1);
        for (int i = 0; i < input.rows; ++i) {
            for (int j = 0; j < input.cols; ++j) {
                float sum = 0;
                int count = 0;
                for (int x = -1; x <= 1; ++x) {
                    for (int y = -1; y <= 1; ++y) {
                        if ((i + x >= 0 && i + x < input.rows) &&
                            (j + y >= 0 && j + y < input.cols)) {
                            sum += input.at<cv::Vec3b>(i + x, j + y)[0];
                            count++;
                        }
                    }
                }
                output.at<uchar>(i, j) = static_cast<uchar>(sum / count);
            }
        }
        return output;
    }
};

// Class to resize an image
class Resizer {
public:
    cv::Mat applyResize(const cv::Mat& input, int newWidth, int newHeight) const {
        cv::Mat output(cv::Size(newWidth, newHeight), CV_8UC3);
        for (int i = 0; i < newHeight; ++i) {
            for (int j = 0; j < newWidth; ++j) {
                float x = static_cast<float>(j) / newWidth * input.cols;
                float y = static_cast<float>(i) / newHeight * input.rows;
                int startX = static_cast<int>(x);
                int startY = static_cast<int>(y);
                int endX = startX + 1;
                int endY = startY + 1;
                if (endX > input.cols - 1) {
                    endX = input.cols - 1;
                }
                if (endY > input.rows - 1) {
                    endY = input.rows - 1;
                }
                for (int k = startX; k < endX; ++k) {
                    for (int l = startY; l < endY; ++l) {
                        output.at<cv::Vec3b>(i, j)[0] += input.at<cv::Vec3b>(l, k)[0];
                        output.at<cv::Vec3b>(i, j)[1] += input.at<cv::Vec3b>(l, k)[1];
                        output.at<cv::Vec3b>(i, j)[2] += input.at<cv::Vec3b>(l, k)[2];
                    }
                }
                output.at<cv::Vec3b>(i, j)[0] /= (endX - startX);
                output.at<cv::Vec3b>(i, j)[1] /= (endX - startX);
                output.at<cv::Vec3b>(i, j)[2] /= (endX - startX);
            }
        }
        return output;
    }
};

// Class to crop an image
class Cropper {
public:
    cv::Mat applyCrop(const cv::Mat& input, int x, int y, int width, int height) const {
        cv::Mat output(cv::Size(width, height), CV_8UC3);
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                float xCoord = static_cast<float>(j) / width * input.cols;
                float yCoord = static_cast<float>(i) / height * input.rows;
                int startX = static_cast<int>(xCoord);
                int startY = static_cast<int>(yCoord);
                if (startX > input.cols - 1) {
                    startX = input.cols - 1;
                }
                if (startY > input.rows - 1) {
                    startY = input.rows - 1;
                }
                output.at<cv::Vec3b>(i, j)[0] = input.at<cv::Vec3b>(startY, startX)[0];
                output.at<cv::Vec3b>(i, j)[1] = input.at<cv::Vec3b>(startY, startX)[1];
                output.at<cv::Vec3b>(i, j)[2] = input.at<cv::Vec3b>(startY, startX)[2];
            }
        }
        return output;
    }
};

// Image processing pipeline class
class ImageProcessor {
public:
    cv::Mat processImage(const cv::Mat& input) const {
        Filter* filter = new Grayscale();
        cv::Mat grayscaleOutput = filter->applyFilter(input);
        delete filter;

        Resizer resizer;
        cv::Mat resizedOutput = resizer.applyResize(grayscaleOutput, 800, 600);

        Cropper cropper;
        cv::Mat croppedOutput = cropper.applyCrop(resizedOutput, 100, 100, 600, 400);

        return croppedOutput;
    }
};

int main() {
    ImageProcessor imageProcessor;
    cv::Mat input = cv::imread("input.jpg");
    cv::Mat output = imageProcessor.processImage(input);
    cv::imwrite("output.jpg", output);
    return 0;
}