#include <iostream>
#include <fstream>
#include <cmath>

int main() {

    std::ifstream fin("sums.txt");
    if (!fin.is_open()) {
        std::cerr << "Error: Could not open sums.txt" << std::endl;
        return 1;
    }

    double a = 0.0;
    double sum = 0.0;
    int n = 0;

    while (fin >> a) {
        sum += a;
        ++n;
    }
    fin.close();

    if (n == 0) {
        std::cerr << "Error: File is empty or no numbers could be read." << std::endl;
        return 1;
    }
    //part a:   compute mean
    double mean = sum / n;
    std::cout << "N = " << n << std::endl;
    std::cout << "Mean = " << mean << std::endl;

    // ----------------------------------------------------
    // Part b:  compute the sample variance
    // ----------------------------------------------------
    fin.open("sums.txt");
    if (!fin.is_open()) {
        std::cerr << "Error: Could not reopen sums.txt" << std::endl;
        return 1;
    }

    double sum_squared_diff = 0.0;
    while (fin >> a) {
        double diff = a - mean;
        sum_squared_diff += diff * diff;
    }
    fin.close();
// compute variance using squared deviation
    double variance = sum_squared_diff / n;
    std::cout << "Variance = " << variance << std::endl;

    // ----------------------------------------------------
    // Part c: Standard deviation: sqrt of variance
    // ----------------------------------------------------
    double std_dev = std::sqrt(variance);
    std::cout << "Standard Deviation = " << std_dev << std::endl;

    return 0;
}
