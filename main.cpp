#include "sales.h"
#include <iostream>
#include <fstream>

int main() {
    using namespace sales;

    Product products[MAX_PRODUCTS];
    int count = 0;

    
    // ¬вод 
    std::cout << "Number of products (1-50): ";
    std::cin >> count;
    if (count < 1 || count > MAX_PRODUCTS) {
        std::cerr << "Invalid number!\n";
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "Product " << (i + 1) << " (Name Quantity Price): ";
        std::cin >> products[i].name >> products[i].quantity >> products[i].price;
        if (products[i].quantity < 0 || products[i].price < 0) {
            std::cerr << "Negative values not allowed!\n";
            return 1;
        }
    }
    

    calculateTotals(products, count);
    writeReport(products, count, "output.txt");

    std::cout << "Program finished. Press Enter to exit...";
    std::cin.ignore();
    std::cin.get();
    return 0;
}