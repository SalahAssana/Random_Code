#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>

// K-Means Clustering class
class KMeans {
public:
    // Constructor
    KMeans(int k, int dim) : k_(k), dim_(dim), centroids_(), clusters_() {}

    // Destructor
    ~KMeans() {}

    // Train the model
    void train(std::vector<std::vector<double>>& data) {
        // Initialize centroids randomly
        for (int i = 0; i < k_; ++i) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<double> dis(0.0, 1.0);
            centroid_[i].resize(dim_);
            for (int j = 0; j < dim_; ++j) {
                centroid_[i][j] = dis(gen);
            }
        }

        // Assign each data point to a cluster
        for (const auto& datapoint : data) {
            double minDist = std::numeric_limits<double>::max();
            int clusterId = -1;
            for (int i = 0; i < k_; ++i) {
                double dist = distance(datapoint, centroid_[i]);
                if (dist < minDist) {
                    minDist = dist;
                    clusterId = i;
                }
            }
            clusters_.push_back(clusterId);
        }

        // Update centroids
        for (int i = 0; i < k_; ++i) {
            std::vector<double> sum(dim_, 0.0);
            int count = 0;
            for (const auto& datapoint : data) {
                if (clusters_[data.size() - clusters_.size() + i] == i) {
                    for (int j = 0; j < dim_; ++j) {
                        sum[j] += datapoint[j];
                    }
                    count++;
                }
            }
            for (int j = 0; j < dim_; ++j) {
                centroid_[i][j] = sum[j] / static_cast<double>(count);
            }
        }

        // Check for convergence
        bool converged = true;
        for (int i = 0; i < k_; ++i) {
            double meanOld = 0.0;
            double meanNew = 0.0;
            int count = 0;
            for (const auto& datapoint : data) {
                if (clusters_[data.size() - clusters_.size() + i] == i) {
                    meanOld += distance(datapoint, centroid_[i]);
                    meanNew += distance(datapoint, newCentroid_(i));
                    count++;
                }
            }
            if (meanOld > 0.0 && std::abs((meanOld - meanNew) / meanOld) > 1e-6) {
                converged = false;
                break;
            }
        }

        // If not converged, retrain
        while (!converged) {
            for (int i = 0; i < k_; ++i) {
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_real_distribution<double> dis(0.0, 1.0);
                centroid_[i].resize(dim_);
                for (int j = 0; j < dim_; ++j) {
                    centroid_[i][j] = dis(gen);
                }
            }

            // Assign each data point to a cluster
            for (const auto& datapoint : data) {
                double minDist = std::numeric_limits<double>::max();
                int clusterId = -1;
                for (int i = 0; i < k_; ++i) {
                    double dist = distance(datapoint, centroid_[i]);
                    if (dist < minDist) {
                        minDist = dist;
                        clusterId = i;
                    }
                }
                clusters_.push_back(clusterId);
            }

            // Update centroids
            for (int i = 0; i < k_; ++i) {
                std::vector<double> sum(dim_, 0.0);
                int count = 0;
                for (const auto& datapoint : data) {
                    if (clusters_[data.size() - clusters_.size() + i] == i) {
                        for (int j = 0; j < dim_; ++j) {
                            sum[j] += datapoint[j];
                        }
                        count++;
                    }
                }
                for (int j = 0; j < dim_; ++j) {
                    centroid_[i][j] = sum[j] / static_cast<double>(count);
                }
            }

            // Check for convergence
            converged = true;
            for (int i = 0; i < k_; ++i) {
                double meanOld = 0.0;
                double meanNew = 0.0;
                int count = 0;
                for (const auto& datapoint : data) {
                    if (clusters_[data.size() - clusters_.size() + i] == i) {
                        meanOld += distance(datapoint, centroid_[i]);
                        meanNew += distance(datapoint, newCentroid_(i));
                        count++;
                    }
                }
                if (meanOld > 0.0 && std::abs((meanOld - meanNew) / meanOld) > 1e-6) {
                    converged = false;
                    break;
                }
            }
        }

        // Print clusters
        for (int i = 0; i < k_; ++i) {
            std::cout << "Cluster " << i << ": ";
            for (const auto& datapoint : data) {
                if (clusters_[data.size() - clusters_.size() + i] == i) {
                    for (int j = 0; j < dim_; ++j) {
                        std::cout << datapoint[j] << " ";
                    }
                    std::cout << "\n";
                }
            }
            std::cout << "\n";
        }
    }

private:
    int k_;
    int dim_;
    std::vector<std::vector<double>> centroid_;
    std::vector<int> clusters_;

    // Calculate distance between two points
    double distance(const std::vector<double>& a, const std::vector<double>& b) {
        double sum = 0.0;
        for (int i = 0; i < dim_; ++i) {
            sum += std::pow(a[i] - b[i], 2);
        }
        return std::sqrt(sum);
    }

    // Get new centroid
    std::vector<std::vector<double>> newCentroid_(int clusterId) {
        std::vector<double> sum(dim_, 0.0);
        int count = 0;
        for (const auto& datapoint : data) {
            if (clusters_[data.size() - clusters_.size() + clusterId] == clusterId) {
                for (int j = 0; j < dim_; ++j) {
                    sum[j] += datapoint[j];
                }
                count++;
            }
        }
        std::vector<std::vector<double>> newCentroid;
        for (int j = 0; j < dim_; ++j) {
            newCentroid.push_back({sum[j] / static_cast<double>(count)});
        }
        return newCentroid;
    }
};

// Main function
int main() {
    int k = 3;
    int dim = 2;

    // Synthetic data
    std::vector<std::vector<double>> data = {
        {1.0, 1.0},
        {1.5, 1.0},
        {2.0, 1.0},
        {2.5, 1.0},
        {3.0, 1.0},
        {3.5, 1.0},
        {4.0, 1.0},
        {4.5, 1.0},
        {5.0, 1.0},
        {1.0, 2.0},
        {1.5, 2.0},
        {2.0, 2.0},
        {2.5, 2.0},
        {3.0, 2.0},
        {3.5, 2.0},
        {4.0, 2.0},
        {4.5, 2.0},
        {5.0, 2.0}
    };

    // Train the model
    KMeans kmeans(k, dim);
    kmeans.train(data);

    return 0;
}

```
