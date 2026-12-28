#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define K 3 // number of clusters
#define DIMENSION 2 // dimensionality of data points
#define MAX_ITERATIONS 1000 // maximum number of iterations for the algorithm to converge

// Define a structure to represent a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(DataPoint p1, DataPoint p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to find the closest cluster for a data point
int find_closest_cluster(DataPoint *data_points, double **cluster_centroids, int num_data_points) {
    int closest_cluster = -1;
    double min_distance = INFINITY;

    for (int i = 0; i < K; i++) {
        double distance = euclidean_distance(data_points[0], *(DataPoint *)(&(*cluster_centroids)[i][0]));
        for (int j = 1; j < num_data_points; j++) {
            distance += euclidean_distance(data_points[j], *(DataPoint *)(&(*cluster_centroids)[i][j * DIMENSION]));
        }
        if (distance < min_distance) {
            min_distance = distance;
            closest_cluster = i;
        }
    }

    return closest_cluster;
}

// Function to update cluster centroids
void update_centroids(DataPoint *data_points, double **old_cluster_centroids, int num_data_points) {
    for (int i = 0; i < K; i++) {
        DataPoint new_centroid;
        new_centroid.x = 0.0;
        new_centroid.y = 0.0;

        for (int j = 0; j < num_data_points; j++) {
            if (find_closest_cluster(data_points, old_cluster_centroids, num_data_points) == i) {
                new_centroid.x += data_points[j].x;
                new_centroid.y += data_points[j].y;
            }
        }

        new_centroid.x /= (double)(num_data_points - (find_closest_cluster(data_points, old_cluster_centroids, num_data_points) != i));
        new_centroid.y /= (double)(num_data_points - (find_closest_cluster(data_points, old_cluster_centroids, num_data_points) != i));

        *(DataPoint *)(&(*old_cluster_centroids)[i][0]) = new_centroid;
    }
}

// Function to run the K-means algorithm
void kmeans(DataPoint *data_points, double **cluster_centroids, int num_data_points) {
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        for (int j = 0; j < num_data_points; j++) {
            int closest_cluster = find_closest_cluster(data_points, cluster_centroids, num_data_points);
            data_points[j].x = *(DataPoint *)(&(*cluster_centroids)[closest_cluster][j * DIMENSION]).x;
            data_points[j].y = *(DataPoint *)(&(*cluster_centroids)[closest_cluster][j * DIMENSION]).y;
        }

        update_centroids(data_points, cluster_centroids, num_data_points);
    }
}

int main() {
    DataPoint *data_points;
    double **cluster_centroids;

    // Synthetic data
    int num_data_points = 10;
    data_points = (DataPoint *)malloc(num_data_points * sizeof(DataPoint));
    for (int i = 0; i < num_data_points; i++) {
        data_points[i].x = (double)(rand() % 100) / 100.0;
        data_points[i].y = (double)(rand() % 100) / 100.0;
    }

    cluster_centroids = (double **)malloc(K * sizeof(double *));
    for (int i = 0; i < K; i++) {
        cluster_centroids[i] = (double *)malloc(num_data_points * DIMENSION * sizeof(double));
        for (int j = 0; j < num_data_points; j++) {
            cluster_centroids[i][j * DIMENSION] = (double)(rand() % 100) / 100.0;
            cluster_centroids[i][(j * DIMENSION) + 1] = (double)(rand() % 100) / 100.0;
        }
    }

    kmeans(data_points, cluster_centroids, num_data_points);

    // Print the final cluster centroids
    for (int i = 0; i < K; i++) {
        printf("Cluster %d centroid: (%f, %f)\n", i, *(DataPoint *)(&(*cluster_centroids)[i][0]).x, *(DataPoint *)(&(*cluster_centroids)[i][1]).y);
    }

    // Free memory
    for (int i = 0; i < K; i++) {
        free(cluster_centroids[i]);
    }
    free(cluster_centroids);
    free(data_points);

    return 0;
}