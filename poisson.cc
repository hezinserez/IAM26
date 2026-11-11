#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

// -----------------------------------------------------------------
// Part c: Function to compute the Poisson probability P(k, mu)
// P(k, mu) = (mu^k * e^-mu) / k!
// Using tgamma(k + 1) for k!
// -----------------------------------------------------------------
double poisson(double mu, int k) {
    return std::pow(mu, k) * std::exp(-mu) / std::tgamma(k + 1);
}

int main() {
    // -------------------------------------------------------------
    // Part a: Read sums.txt and count frequencies in a vector of size 11
    // -------------------------------------------------------------
    std::ifstream file("sums.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file sums.txt" << std::endl;
        return 1;
    }

    std::vector<int> counts(11, 0);
    int number;
    int N = 0;
    double sum = 0.0;

    while (file >> number) {
        counts.at(number) += 1;  // Bounds-checked increment
        sum += number;
        N++;
    }
    file.close();

    double n_bar = (N > 0) ? (sum / N) : 0.0;

    std::cout << "N = " << N << std::endl;
    std::cout << "Mean (n_bar) = " << n_bar << std::endl;
    std::cout << "Counts:" << std::endl;

    for (unsigned int k = 0; k < counts.size(); ++k) {
        std::cout << k << ": " << counts[k] << std::endl;
    }

    // -------------------------------------------------------------
    // Part b: Write out hist.txt (2 columns: k, counts)
    // -------------------------------------------------------------
    std::ofstream outHist("hist.txt");
    if (!outHist.is_open()) {
        std::cerr << "Error: Could not create hist.txt" << std::endl;
        return 1;
    }

    for (unsigned int k = 0; k < counts.size(); ++k) {
        outHist << k << " " << counts[k] << "\n";
    }
    outHist.close();
    std::cout << "Successfully written hist.txt" << std::endl;

    // -------------------------------------------------------------
    // Part c: Write out histpoi.txt (3 columns: k, counts, N*P(k, mu))
    // -------------------------------------------------------------
    std::ofstream outHistPoi("histpoi.txt");
    if (!outHistPoi.is_open()) {
        std::cerr << "Error: Could not create histpoi.txt" << std::endl;
        return 1;
    }

    double mu = n_bar; // Use the sample mean n_bar as the mu parameter

    for (unsigned int k = 0; k < counts.size(); ++k) {
        double prediction = N * poisson(mu, k);
        outHistPoi << k << " " << counts[k] << " " << prediction << "\n";
    }
    outHistPoi.close();
    std::cout << "Successfully written histpoi.txt" << std::endl;

    return 0;
}
