// This implementation for K-means clustering uses the K-means++ method

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>

struct Point {
    double x, y, z;            // Coordinates of the point
    int assignedCentroid;      // ID of the centroid to which this point is assigned
};

struct Centroid {
    double x, y, z;            // Coordinates of the centroid
    int id;                    // Unique identifier for the centroid
    std::vector<Point> assignedPoints; // List of points assigned to this centroid
};

// Function to calculate the Euclidean distance between a point and a centroid
double calculateDistance(const Point &p, const Centroid &c) {
    return std::sqrt(std::pow(p.x - c.x, 2) + std::pow(p.y - c.y, 2) + std::pow(p.z - c.z, 2));
}

// Function to calculate the Within-Cluster Sum of Squares (WCSS) for the centroids
double calculateWCSS(const std::vector<Centroid> &centroids) {
    double wcss = 0.0; 
    // Iterate over each centroid
    for (const auto &c : centroids) {
        // For each point assigned to this centroid, calculate the squared distance from the centroid
        for (const auto &p : c.assignedPoints) {
            wcss += std::pow(p.x - c.x, 2) + std::pow(p.y - c.y, 2) + std::pow(p.z - c.z, 2);
        }
    }
    return wcss; 
}

// Function to initialize the centroids using K-means++ method
void initializeCentroids(std::vector<Centroid> &centroids, const std::vector<Point> &points, int k) {
    srand(static_cast<unsigned int>(time(0)));

    // Step 1: Select the first centroid randomly from the data points
    int firstIndex = rand() % points.size();
    centroids[0].x = points[firstIndex].x;
    centroids[0].y = points[firstIndex].y;
    centroids[0].z = points[firstIndex].z;
    centroids[0].id = 1; // Set the first centroid ID

    // Step 2: Select remaining centroids
    for (int i = 1; i < k; ++i) {
        std::vector<double> distances(points.size());
        double totalDistance = 0.0;

        // Calculate the distance from each point to the nearest centroid
        for (size_t j = 0; j < points.size(); ++j) {
            double minDistance = std::numeric_limits<double>::max();
            for (int m = 0; m < i; ++m) {
                double distance = calculateDistance(points[j], centroids[m]);
                if (distance < minDistance) {
                    minDistance = distance; // Find the nearest centroid
                }
            }
            distances[j] = minDistance; // Store the minimum distance
            totalDistance += minDistance; // Accumulate the total distance
        }

        // Step 3: Choose the next centroid based on weighted probability
        double randomValue = static_cast<double>(rand()) / RAND_MAX * totalDistance;
        double cumulativeDistance = 0.0;

        for (size_t j = 0; j < points.size(); ++j) {
            cumulativeDistance += distances[j];
            if (cumulativeDistance >= randomValue) {
                centroids[i].x = points[j].x; // Set the centroid's coordinates
                centroids[i].y = points[j].y;
                centroids[i].z = points[j].z;
                centroids[i].id = i + 1; // Set the centroid ID
                break;
            }
        }
    }
}

// Function to assign points to the nearest centroid based on the calculated distance
void assignPointsToCentroids(std::vector<Point> &points, std::vector<Centroid> &centroids) {
    // Clear previously assigned points from centroids
    for (auto &c : centroids) {
        c.assignedPoints.clear();
    }
    
    // Iterate through each point to find the closest centroid
    for (auto &p : points) {
        double minDistance = std::numeric_limits<double>::max(); // Start with the maximum possible distance
        int closestCentroidId = -1; // Initialize the closest centroid ID

        // Find the closest centroid to the point
        for (auto &c : centroids) {
            double distance = calculateDistance(p, c); // Calculate distance to centroid
            if (distance < minDistance) { // If this centroid is closer
                minDistance = distance; // Update minimum distance
                closestCentroidId = c.id; // Update closest centroid ID
            }
        }
        
        p.assignedCentroid = closestCentroidId; // Assign the closest centroid to the point
        centroids[closestCentroidId - 1].assignedPoints.push_back(p); // Add the point to the centroid's assigned points
    }
}

// Function to update the position of centroids based on the assigned points
bool updateCentroids(std::vector<Centroid> &centroids) {
    bool converged = true; // Flag to check if centroids have converged

    // Iterate over each centroid to update its position
    for (auto &c : centroids) {
        if (c.assignedPoints.empty()) continue; // Skip if no points are assigned
        
        double newX = 0.0, newY = 0.0, newZ = 0.0; // Initialize new centroid position
        // Sum the coordinates of the assigned points
        for (auto &p : c.assignedPoints) {
            newX += p.x;
            newY += p.y;
            newZ += p.z;
        }
        
        // Calculate the mean position of the assigned points
        newX /= c.assignedPoints.size();
        newY /= c.assignedPoints.size();
        newZ /= c.assignedPoints.size();
        
        // Check if the centroid has moved significantly
        if (std::fabs(c.x - newX) > 1e-4 || std::fabs(c.y - newY) > 1e-4 || std::fabs(c.z - newZ) > 1e-4) {
            converged = false; // Centroid has moved, so we have not converged
            c.x = newX; // Update centroid's x-coordinate
            c.y = newY; // Update centroid's y-coordinate
            c.z = newZ; // Update centroid's z-coordinate
        }
    }
    return converged; 
}

// Main function for performing K-means clustering
void kMeansClustering(std::vector<Point> &points, int k) {
    std::vector<Centroid> centroids(k); // Create a vector to hold centroids
    initializeCentroids(centroids, points, k); // Initialize centroids using K-means++

    int maxIterations = 100; // Maximum number of iterations to run
    int iterations = 0; // Counter for iterations
    bool converged = false; // Flag to track convergence
    
    // Loop until convergence or maximum iterations reached
    while (iterations < maxIterations && !converged) {
        assignPointsToCentroids(points, centroids); // Assign points to the nearest centroid
        converged = updateCentroids(centroids); // Update centroids and check for convergence
        double currentWCSS = calculateWCSS(centroids); // Calculate current WCSS
        std::cout << "Iteration " << iterations + 1 << " - WCSS: " << currentWCSS << std::endl; // Output the WCSS
        iterations++; 
    }

    // Output the results of clustering
    std::cout << "Number of iterations: " << iterations << std::endl;
    std::cout << "Final Centroid Positions:" << std::endl;
    for (const auto &c : centroids) {
        std::cout << "Centroid " << c.id << ": (" << c.x << ", " << c.y << ", " << c.z 
                  << ") - Number of points assigned: " << c.assignedPoints.size() << std::endl;
    }

    std::cout << "Point Assignments:" << std::endl;
    for (const auto &p : points) {
        std::cout << "Point (" << p.x << ", " << p.y << ", " << p.z << ") -> Centroid " 
                  << p.assignedCentroid << std::endl;
    }
}

int main() {
    // Initialize a set of points in 3D space for clustering
    std::vector<Point> points = {
        {3.0, 3.5, 2.1}, {4.1, 2.9, 3.4}, {2.9, 3.1, 2.8}, {3.2, 3.6, 2.3}, {4.0, 2.5, 3.2},
        {10.0, 10.1, 10.2}, {10.5, 9.5, 10.8}, {11.0, 10.3, 11.2}, {10.2, 10.6, 10.4}, {10.7, 9.9, 10.5},
        {8.0, 1.5, 2.0}, {7.8, 1.6, 2.1}, {7.6, 1.7, 1.9}, {7.9, 1.3, 2.2}, {8.2, 1.8, 1.8},
        {15.0, 15.5, 14.0}, {14.5, 15.2, 15.8}, {15.3, 14.9, 15.5}, {15.1, 15.0, 15.1}, {14.8, 15.6, 14.7},
        {5.0, 5.1, 5.2}, {5.3, 5.0, 5.4}, {5.2, 5.4, 5.5}, {5.1, 5.3, 5.1}, {5.5, 5.2, 5.3},
        {12.0, 12.5, 12.0}, {12.5, 12.0, 12.3}, {12.2, 12.7, 12.4}, {12.6, 12.1, 12.8}, {12.1, 12.3, 12.2},
        {18.0, 19.0, 18.5}, {17.5, 18.5, 19.0}, {18.3, 19.2, 18.7}, {17.9, 18.0, 18.4}, {18.2, 19.1, 18.9},
        {6.0, 7.0, 6.0}, {6.5, 6.8, 6.1}, {6.2, 6.0, 6.5}, {6.4, 7.2, 6.3}, {6.1, 6.3, 6.6},
        {17.0, 16.5, 17.5}, {17.2, 17.0, 17.1}, {17.6, 17.3, 17.4}, {17.8, 16.8, 17.0}, {17.3, 17.5, 17.2},
        {1.0, 1.0, 1.0}, {2.0, 1.5, 1.2}, {1.5, 2.0, 1.4}, {1.2, 1.8, 1.1}, {1.8, 1.3, 1.7},
        {14.0, 13.5, 15.0}, {14.3, 14.1, 14.9}, {14.5, 13.8, 14.7}, {14.6, 14.2, 15.2}, {14.4, 14.0, 14.5}
    };
    
    int k = 7; // Number of clusters to form
    std::cout << "When k = " << k << ".\n"<< std::endl;
    kMeansClustering(points, k);
    
    return 0;
}
