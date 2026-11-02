#include <iostream>
#include <fstream>

int main() {
    // Open the input file containing data pairs
    std::ifstream fin("data.txt");
    if (!fin.is_open()) {
        std::cerr << "Error: Could not open data.txt" << std::endl;
        return 1;
    }

    // Open the output file to write the results
    std::ofstream fout("sums.txt");
    if (!fout.is_open()) {
        std::cerr << "Error: Could not open sums.txt for writing" << std::endl;
        fin.close();
        return 1;
    }

    double num1, num2;
    int count = 0;

    // Read pairs until the end of the file or up to 234 lines
    while (fin >> num1 >> num2) {
        double sum = num1 + num2;
        
        // Write the calculated sum into sums.txt
        fout << sum << std::endl;
        
        count++;
    }

    std::cout << "Successfully processed " << count << " pairs into sums.txt" << std::endl;

    // Close both files
    fin.close();
    fout.close();

    return 0;
}
