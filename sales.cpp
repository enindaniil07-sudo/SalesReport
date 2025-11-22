#include "sales.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

namespace sales {

    bool loadFromFile(const std::string& filename, Product products[], int& count) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: cannot open file '" << filename << "'\n";
            return false;
        }

        file >> count;
        if (count <= 0 || count > MAX_PRODUCTS) {
            std::cerr << "Error: invalid number of products\n";
            return false;
        }

        for (int i = 0; i < count; ++i) {
            if (!(file >> products[i].name >> products[i].quantity >> products[i].price)) {
                std::cerr << "Error reading product " << (i + 1) << "\n";
                count = 0;
                return false;
            }
            if (products[i].quantity < 0 || products[i].price < 0) {
                std::cerr << "Error: negative values are not allowed\n";
                count = 0;
                return false;
            }
        }
        return true;
    }

    void calculateTotals(Product products[], int count) {
        for (int i = 0; i < count; ++i) {
            products[i].total = products[i].quantity * products[i].price;
        }
    }

    int findMostExpensive(const Product products[], int count) {
        int idx = 0;
        for (int i = 1; i < count; ++i) {
            if (products[i].total > products[idx].total) idx = i;
        }
        return idx;
    }

    void sortByTotalDescending(Product products[], int count) {
        std::sort(products, products + count,
            [](const Product& a, const Product& b) { return a.total > b.total; });
    }

    void writeReport(const Product original[], int count, const std::string& filename) {
        std::ofstream out(filename);
        if (!out.is_open()) {
            std::cerr << "Error: cannot create output file\n";
            return;
        }

        out << std::fixed << std::setprecision(2);

        for (int i = 0; i < count; ++i) {
            out << "Product: " << original[i].name << ", Total cost: " << original[i].total << "\n";
        }

        int maxIdx = findMostExpensive(original, count);
        out << "Most expensive product: " << original[maxIdx].name
            << " (" << original[maxIdx].total << ")\n";

        Product sorted[MAX_PRODUCTS];
        for (int i = 0; i < count; ++i) sorted[i] = original[i];
        sortByTotalDescending(sorted, count);

        out << "Products by total cost (descending):\n";
        for (int i = 0; i < count; ++i) {
            out << (i + 1) << ". " << sorted[i].name << ": " << sorted[i].total << "\n";
        }

        std::cout << "Report saved to '" << filename << "'\n";
    }

} // namespace sales