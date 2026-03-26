#include "VacuumWorld.h"

int main() {
    VacuumWorld vacuumWorld(6, 10); // Initialize with rows and cols (6 rows, 10 cols)
    std::cout << "Loading grid from 'sample_input.csv'" << std::endl;
    vacuumWorld.loadGridFromFile("sample_input.csv"); 
    std::cout << "Starting cleaning process" << std::endl;
    vacuumWorld.startCleaning();
    return 0;
}
