#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <random>
#include <iomanip>
#include <limits>

#define PI 3.141592653589793

using namespace std;

// Activation functions

// Bipolar Sigmoid function:
// σ(x) = 2 / (1 + e^(-x)) - 1
// It maps input values to a range between -1 and 1.
double bipolarSigmoid(double x) {
    return 2.0 / (1.0 + exp(-x)) - 1.0;
}

// Unipolar Sigmoid function:
// σ(x) = 1 / (1 + e^(-x))
// It maps input values to a range between 0 and 1.
double unipolarSigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

// ReLU (Rectified Linear Unit) Activation function:
// ReLU(x) = max(0, x)
// It outputs 0 for negative inputs and the input itself for positive inputs.
double reluActivation(double x) {
    return std::max(0.0, x); 
}

// Linear Activation Function
// Returns the input value as is.
double linearActivation(double x) {
    return x;
}

// Neural Network class
class NeuralNetwork {
public:
    vector<vector<vector<double>>> weights; // Weights for layers
    vector<vector<double>> biases;          // Biases for layers
    vector<string> activationFuncs;         // Activation functions for layers

    NeuralNetwork(vector<int> layers, vector<string> activations) {
        activationFuncs = activations;
        initializeNetwork(layers);
    }

    void initializeNetwork(const vector<int>& layers) {
        random_device rd;
        mt19937 gen(rd());
        // Uniform distribution, method found on https://mmuratarat.github.io/2019-02-25/xavier-glorot-he-weight-init
        for (size_t i = 1; i < layers.size(); ++i) {
            double initRange = sqrt(6.0 / (layers[i - 1] + layers[i]));
            uniform_real_distribution<> dist(-initRange, initRange);

            // Initialize weights and biases
            weights.push_back(vector<vector<double>>(layers[i], vector<double>(layers[i - 1])));
            biases.push_back(vector<double>(layers[i]));

            // Fill weights and biases
            for (auto& neuronWeights : weights.back()) {
                for (auto& weight : neuronWeights) {
                    weight = dist(gen);
                }
            }

            for (auto& bias : biases.back()) {
                bias = dist(gen);
            }
        }
    }

    double activate(double x, const string& func) {
        if (func == "bipolarSigmoid") return bipolarSigmoid(x);
        if (func == "unipolarSigmoid") return unipolarSigmoid(x);
        if (func == "reluActivation") return reluActivation(x);
        if (func == "linear") return linearActivation(x);
        return x; // Linear by default
    }

    // Matrix multiplication 
    double forward(vector<double> input) {
        for (size_t i = 0; i < weights.size(); ++i) {
            vector<double> nextInput(weights[i].size(), 0.0);
            for (size_t j = 0; j < weights[i].size(); ++j) {
                nextInput[j] = biases[i][j];
                for (size_t k = 0; k < input.size(); ++k) {
                    nextInput[j] += weights[i][j][k] * input[k];
                }
                nextInput[j] = activate(nextInput[j], activationFuncs[i]);
            }
            input = nextInput;
        }
        return input[0]; // Single output
    }
};

// Particle class for PSO
struct Particle {
    vector<vector<vector<double>>> position;
    vector<vector<vector<double>>> velocity;
    vector<vector<vector<double>>> bestPosition;
    double bestFitness;

    Particle(const NeuralNetwork& nn) {
        position = nn.weights;
        velocity = position;
        bestPosition = position;
        bestFitness = numeric_limits<double>::max();

        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> dist(-0.1, 0.1);

        for (auto& layer : velocity) {
            for (auto& neuron : layer) {
                for (auto& v : neuron) {
                    v = dist(gen);
                }
            }
        }
    }
};

// Mean Squared Error (MSE)
double calculateMSE(const vector<pair<double, double>>& data, NeuralNetwork& nn) {
    double mse = 0.0;
    for (const auto& point : data) {
        double predicted = nn.forward({point.first});   // point.first = predicted
        mse += pow(predicted - point.second, 2);        // point.second = actual
    }
    return mse / data.size();
}

// Particle Swarm Optimization
void trainWithPSO(NeuralNetwork& nn, const vector<pair<double, double>>& trainingData, int epochs, int swarmSize) {
    vector<Particle> swarm;
    Particle globalBest(nn);
    globalBest.bestFitness = numeric_limits<double>::max();

    // Initialize particles
    for (int i = 0; i < swarmSize; ++i) {
        swarm.emplace_back(nn);
        if (swarm[i].bestFitness < globalBest.bestFitness) {
            globalBest = swarm[i];
        }
    }

    double w = 0.7; // Inertia weight
    double c1 = 1.5; // Cognitive coefficient
    double c2 = 1.5; // Social coefficient

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(0.0, 1.0);

    vector<double> errorHistory;

    for (int epoch = 0; epoch < epochs; ++epoch) {
        double epochFitness = 0.0;
        for (auto& particle : swarm) {
            // Evaluate fitness using calculateMSE
            nn.weights = particle.position;
            double fitness = calculateMSE(trainingData, nn);
            epochFitness += fitness;

            // Update particle's best position
            if (fitness < particle.bestFitness) {
                particle.bestFitness = fitness;
                particle.bestPosition = particle.position;
            }

            // Update global best
            if (fitness < globalBest.bestFitness) {
                globalBest = particle;
            }
        }

        errorHistory.push_back(epochFitness / swarmSize);
        cout << "Epoch " << epoch + 1 << ", Global Best Fitness: " << globalBest.bestFitness << ", Avg Error: " << epochFitness / swarmSize << endl;

        // Update velocity and position for each particle
        for (auto& particle : swarm) {
            for (size_t i = 0; i < particle.velocity.size(); ++i) {
                for (size_t j = 0; j < particle.velocity[i].size(); ++j) {
                    for (size_t k = 0; k < particle.velocity[i][j].size(); ++k) {
                        double r1 = dist(gen);
                        double r2 = dist(gen);

                        particle.velocity[i][j][k] =
                            w * particle.velocity[i][j][k] +
                            c1 * r1 * (particle.bestPosition[i][j][k] - particle.position[i][j][k]) +
                            c2 * r2 * (globalBest.bestPosition[i][j][k] - particle.position[i][j][k]);

                        particle.position[i][j][k] += particle.velocity[i][j][k];
                    }
                }
            }
        }
    }

    // Set neural network weights to global best
    nn.weights = globalBest.bestPosition;

    // Save error history
    ofstream errorFile("errorHistory.csv");
    errorFile << "Epoch,Error\n";
    for (size_t i = 0; i < errorHistory.size(); ++i) {
        errorFile << i + 1 << "," << errorHistory[i] << "\n";
    }
}

int main() {
    // Training data for sine graph
    vector<pair<double, double>> trainingData;
    for (double x = -3 * PI; x <= 3 * PI; x += 0.05) { 
        trainingData.emplace_back(x, sin(x)); 
    }

    // Initialize neural network with activation functions
    vector<int> layers = {1, 5, 5, 1}; 
    vector<string> activations = {"bipolarSigmoid", "bipolarSigmoid", "bipolarSigmoid", "bipolarSigmoid"}; 
    NeuralNetwork nn(layers, activations);

    // Train with PSO
    cout << "Training with PSO..." << endl;
    trainWithPSO(nn, trainingData, 1000, 50); 

    // Evaluate and output results
    ofstream outFile("data_NN.csv");
    outFile << "Domain,Predicted,Actual\n";
    cout << "Domain\tPredicted\tActual\n";
    for (const auto& data : trainingData) {
        double predicted = nn.forward({data.first});
        outFile << data.first << "," << predicted << "," << data.second << "\n";
        cout << data.first << "\t" << predicted << "\t" << data.second << endl;
    }

    return 0;
}
