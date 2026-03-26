#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <cmath>
#include <algorithm>
#include <sstream>

// Decision Tree Node
class Node {
public:
    std::string feature; // Feature to split on
    std::map<std::string, Node*> children; // Child nodes
    std::string decision; // Decision at the leaf node (e.g., Yes or No)
    int featureIndex; // Index of the feature

    Node() : featureIndex(-1) {}
};

// Function to calculate entropy
double calculateEntropy(const std::vector<std::string>& labels) {
    std::map<std::string, int> count;
    for (const auto& label : labels) {
        count[label]++;
    }

    double entropy = 0.0;
    for (const auto& entry : count) {
        double p = static_cast<double>(entry.second) / labels.size();
        if (p > 0) {
            entropy -= p * log2(p);
        }
    }
    return entropy;
}

// Function to calculate information gain
double calculateInformationGain(const std::vector<std::vector<std::string>>& data, int featureIndex, const std::vector<std::string>& labels) {
    double totalEntropy = calculateEntropy(labels);
    std::cout << "Total Entropy for feature index " << featureIndex << ": " << totalEntropy << std::endl;

    std::map<std::string, std::vector<std::string>> subsets;
    for (size_t i = 0; i < data.size(); ++i) {
        subsets[data[i][featureIndex]].push_back(labels[i]);
    }

    double weightedEntropy = 0.0;
    for (const auto& subset : subsets) {
        double subsetEntropy = calculateEntropy(subset.second);
        weightedEntropy += (static_cast<double>(subset.second.size()) / labels.size()) * subsetEntropy;

        std::cout << "Subset for value " << subset.first << " has " << subset.second.size() << " items. Entropy: " << subsetEntropy << std::endl;
    }

    double informationGain = totalEntropy - weightedEntropy;
    std::cout << "Information Gain for feature index " << featureIndex << ": " << informationGain << std::endl;
    return informationGain;
}

// Function to build the decision tree
Node* buildDecisionTree(const std::vector<std::vector<std::string>>& data, const std::vector<std::string>& labels, const std::vector<std::string>& features) {
    // Base case: if all labels are the same, return a leaf node
    if (std::all_of(labels.begin(), labels.end(), [&](const std::string& label) { return label == labels[0]; })) {
        Node* leaf = new Node();
        leaf->decision = labels[0];
        std::cout << "Base Case ran" << std::endl;
        return leaf;
    }

    // If no features left, return the most common label
    if (features.empty()) {
        Node* leaf = new Node();
        std::map<std::string, int> count;
        for (const auto& label : labels) {
            count[label]++;
        }
        leaf->decision = std::max_element(count.begin(), count.end(), [](const auto& a, const auto& b) {
            return a.second < b.second;
        })->first;
        std::cout << "Most common Label Case ran" << std::endl;
        return leaf;
    }

    // Find the best feature to split on
    double bestGain = -1;
    int bestFeatureIndex = -1;
    for (size_t i = 0; i < features.size(); ++i) {
        double gain = calculateInformationGain(data, i, labels);
        std::cout << "Feature: " << features[i] << ", Gain: " << gain << std::endl;
        if (gain > bestGain) {
            bestGain = gain;
            bestFeatureIndex = i;
        }
    }

    // If no feature was chosen, something went wrong
    if (bestFeatureIndex == -1) {
        std::cout << "Error: No best feature selected." << std::endl;
        return nullptr;
    }

    // Create a new node for the best feature
    Node* node = new Node();
    node->feature = features[bestFeatureIndex];
    node->featureIndex = bestFeatureIndex;

    // Create subsets of the data for each value of the best feature
    std::map<std::string, std::vector<std::vector<std::string>>> subsets;
    for (size_t i = 0; i < data.size(); ++i) {
        subsets[data[i][bestFeatureIndex]].push_back(data[i]);
    }

    // Check if any subset is empty and handle it
    for (const auto& subset : subsets) {
        if (subset.second.empty()) {
            std::cout << "Warning: Empty subset found for feature '" << node->feature << "' value '" << subset.first << "'. Skipping." << std::endl;
        }
    }

    // Recursively build child nodes
    std::vector<std::string> newFeatures = features;
    newFeatures.erase(newFeatures.begin() + bestFeatureIndex); // Remove the used feature

    for (const auto& subset : subsets) {
        // Skip empty subsets
        if (subset.second.empty()) continue;

        std::vector<std::string> newLabels;
        
        // Create a map to associate each instance with its corresponding label
        for (const auto& instance : subset.second) {
            auto it = std::find(data.begin(), data.end(), instance);
            if (it != data.end()) {
                size_t index = std::distance(data.begin(), it);
                newLabels.push_back(labels[index]);
            }
        }

        std::cout << "Building subtree for feature '" << node->feature << "' value '" << subset.first << "' with " << subset.second.size() << " samples.\n";
        node->children[subset.first] = buildDecisionTree(subset.second, newLabels, newFeatures);
    }

    return node;
}

void printDecisionTree(Node* node, std::ostream& out, int level = 0) {
    if (node == nullptr) return;

    for (int i = 0; i < level; ++i) {
        out << "  ";  // Indentation
    }

    // Print the current node
    if (!node->decision.empty()) {
        out << "- " << node->decision << std::endl;
    } else {
        out << "- " << node->feature << "?" << std::endl;  // Print the feature question

        for (const auto& child : node->children) {
            for (int i = 0; i < level + 1; ++i) {
                out << "  ";  // More indentation for child nodes
            }
            out << child.first << ":" << std::endl;
            printDecisionTree(child.second, out, level + 2);  // Recursively print the child nodes
        }
    }
}

// Classify using the decision tree with debugging statements
std::string classifyInstance(Node* root, const std::vector<std::string>& instance, const std::vector<std::string>& features) {
    if (!root) {
        std::cerr << "Error: root node is null." << std::endl;
        return "";
    }

    // Navigate through the decision tree
    while (root != nullptr) {
        if (!root->children.empty()) {
            std::string featureValue = instance[root->featureIndex];
            std::cout << "Current node feature: " << root->feature 
                      << " with index " << root->featureIndex 
                      << ". Instance value: " << featureValue << std::endl;

            if (root->children.find(featureValue) != root->children.end()) {
                root = root->children[featureValue];
            } else {
                std::cout << "Value not found in children. Returning decision: " << root->decision << std::endl;
                return root->decision;  // Return the decision if the value is not found
            }
        } else {
            std::cout << "Reached leaf node. Returning decision: " << root->decision << std::endl;
            return root->decision;  // If leaf node, return the decision
        }
    }

    std::cout << "Warning: Reached end of classification loop without finding a leaf node." << std::endl;
    return "";  // Fallback case
}

// Function to convert WaitEstimate string to a numeric value
double convertWaitEstimate(const std::string& estimate) {
    if (estimate == "0-10") return 5;
    if (estimate == "10-30") return 20;
    if (estimate == "30-60") return 45;
    if (estimate == ">60") return 60;
    std::cerr << "Warning: Unrecognized WaitEstimate value: " << estimate << std::endl;
    return 0; // Default case
}

// Function to read the CSV file and process the data
void readCSV(const std::string& filename, std::vector<std::vector<std::string>>& data,
             std::vector<std::string>& labels, std::vector<std::string>& featureNames) {
    std::ifstream file(filename);
    std::string line;

    // Check if the file is open
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    // Read header (feature names)
    std::getline(file, line);
    std::stringstream headerStream(line);
    std::string feature;

    while (std::getline(headerStream, feature, ',')) {
        featureNames.push_back(feature);
    }

    // Read data
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::vector<std::string> row;
        std::string value;

        while (std::getline(ss, value, ',')) {
            row.push_back(value);
        }

        // Assuming that the last column contains the label (WillWait)
        labels.push_back(row.back());
        row.pop_back(); // Remove the label from the row data
        data.push_back(row);
    }

    file.close();
}

void removeIrrelevantColumns(std::vector<std::vector<std::string>>& data, std::vector<std::string>& featureNames) {
    // Assuming the "ID" is the first column and "Decision" is the last column
    for (auto& row : data) {
        row.erase(row.begin()); // Remove "ID" column (first column)
        row.pop_back();         // Remove "Decision" column (last column)
    }
    featureNames.erase(featureNames.begin()); // Remove "ID" feature
    featureNames.pop_back();                   // Remove "Decision" feature
}

// Calculate accuracy by comparing predictions to actual labels
double calculateAccuracy(const std::vector<std::string>& predictions, const std::vector<std::string>& actualLabels) {
    int correct = 0;
    int total = actualLabels.size();

    for (size_t i = 0; i < actualLabels.size(); ++i) {
        if (predictions[i] == actualLabels[i]) {
            correct++;
        }
    }

    return (static_cast<double>(correct) / total) * 100;
}

// Write output with predictions to a CSV file with added debug output for each prediction
void writeOutputWithPredictions(const std::string& filename, const std::vector<std::vector<std::string>>& data, 
                                const std::vector<std::string>& features, Node* root, 
                                std::vector<std::string>& predictions) {
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    outFile << "ID,Alternate,Bar,Fri/Sat,Hungry,Patrons,Price,Raining,Reservation,Type,WaitEstimate,Decision,PredictedWillWait\n";
    std::cout << "Writing to " << filename << std::endl;

    for (const auto& row : data) {
        std::string predictedClass = classifyInstance(root, row, features);
        
        if (predictedClass.empty()) {
            std::cerr << "Warning: Predicted class is empty for instance ID " << row[0] << ".\n";
        } else {
            std::cout << "Predicted class for instance " << row[0] << " is: " << predictedClass << std::endl;
        }
        
        predictions.push_back(predictedClass); // Collect predictions for accuracy calculation

        outFile << row[0] << ",";  // Assuming first column is ID
        for (size_t i = 1; i < row.size(); ++i) {
            outFile << row[i] << ",";
        }
        outFile << predictedClass << "\n";
    }
    outFile.close();
}

int main() {
    std::vector<std::vector<std::string>> data;
    std::vector<std::string> labels;
    std::vector<std::string> featureNames;

    // Read the CSV file and get the data and labels
    std::cout << "Reading TrainingData.csv..." << std::endl;
    readCSV("TrainingData.csv", data, labels, featureNames);
    removeIrrelevantColumns(data, featureNames);
    std::cout << "Finished reading TrainingData.csv." << std::endl;

    // Build the decision tree
    std::cout << "Starting to build the decision tree." << std::endl;
    Node* tree = buildDecisionTree(data, labels, featureNames);
    if (!tree) {
        std::cerr << "Error: Tree construction returned null." << std::endl;
        return -1;
    }
    std::cout << "Finished building the decision tree." << std::endl;

    // Print the decision tree
    std::ofstream treeOut("decision_tree_output.txt");
    printDecisionTree(tree, treeOut);

    // Read the test data
    std::vector<std::vector<std::string>> testData;
    std::vector<std::string> testLabels;  // Actual labels for testing
    std::cout << "Reading TestingData.csv..." << std::endl;
    readCSV("TestingData.csv", testData, testLabels, featureNames);

    // Store predictions for accuracy calculation
    std::vector<std::string> predictions;
    std::cout << "Writing output with predictions..." << std::endl;
    writeOutputWithPredictions("TestData_with_predictions.csv", testData, featureNames, tree, predictions);

    // Ensure predictions were made before calculating accuracy
    if (predictions.empty()) {
        std::cerr << "Error: Predictions array is empty. Accuracy cannot be calculated." << std::endl;
        return -1;
    }

    // Calculate and display accuracy
    double accuracy = calculateAccuracy(predictions, testLabels);
    std::cout << "Accuracy of the decision tree on test data: " << accuracy << "%" << std::endl;

    return 0;
}