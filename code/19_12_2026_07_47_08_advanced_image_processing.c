#include <stdio.h>
#include <stdlib.h>
#include "image_processing.h"

// Define a structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to filter an image using the median filter algorithm
Image* apply_median_filter(Image* img) {
    // Allocate memory for the output image
    Image* out_img = (Image*)malloc(sizeof(Image));
    out_img->width = img->width;
    out_img->height = img->height;
    out_img->data = (unsigned char*)malloc(img->width * img->height);

    // Apply the median filter algorithm
    int i, j;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            int sum = 0;
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < img->height && j + l >= 0 && j + l < img->width) {
                        sum += img->data[i * img->width + j];
                        count++;
                    }
                }
            }
            out_img->data[i * img->width + j] = (sum / count);
        }
    }

    return out_img;
}

// Function to threshold an image using the Otsu's thresholding algorithm
Image* apply_otsu_threshold(Image* img, float threshold) {
    // Allocate memory for the output image
    Image* out_img = (Image*)malloc(sizeof(Image));
    out_img->width = img->width;
    out_img->height = img->height;
    out_img->data = (unsigned char*)malloc(img->width * img->height);

    // Apply the Otsu's thresholding algorithm
    int i, j;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            if (img->data[i * img->width + j] > threshold) {
                out_img->data[i * img->width + j] = 255;
            } else {
                out_img->data[i * img->width + j] = 0;
            }
        }
    }

    return out_img;
}

// Function to resize an image using the nearest neighbor interpolation algorithm
Image* apply_nearest_neighbor_resize(Image* img, int new_width, int new_height) {
    // Allocate memory for the output image
    Image* out_img = (Image*)malloc(sizeof(Image));
    out_img->width = new_width;
    out_img->height = new_height;
    out_img->data = (unsigned char*)malloc(new_width * new_height);

    // Apply the nearest neighbor interpolation algorithm
    int i, j;
    for (i = 0; i < new_height; i++) {
        for (j = 0; j < new_width; j++) {
            int x = j % (img->width / new_width);
            int y = i % (img->height / new_height);
            out_img->data[i * new_width + j] = img->data[y * img->width + x];
        }
    }

    return out_img;
}

// Function to free the memory allocated for an image
void free_image(Image* img) {
    if (img != NULL) {
        free(img->data);
        free(img);
    }
}

int main() {
    // Load an image file
    Image* img = load_image("image.jpg");

    // Apply a median filter to the image
    Image* filtered_img = apply_median_filter(img);

    // Apply Otsu's thresholding to the filtered image
    Image* thresholded_img = apply_otsu_threshold(filtered_img, 127.5);

    // Resize the thresholded image to half its original size using nearest neighbor interpolation
    Image* resized_img = apply_nearest_neighbor_resize(thresholded_img, img->width / 2, img->height / 2);

    // Display the resized image
    display_image(resized_img);

    // Free the memory allocated for all images
    free_image(img);
    free_image(filtered_img);
    free_image(thresholded_img);
    free_image(resized_img);

    return 0;
}