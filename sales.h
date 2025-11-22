#ifndef SALES_H
#define SALES_H

#include <string>

namespace sales {

    constexpr int MAX_PRODUCTS = 50;

    // Структура товара
    struct Product {
        std::string name;
        int         quantity = 0;
        float       price = 0.0f;
        float       total = 0.0f;
    };

    bool loadFromFile(const std::string& filename, Product products[], int& count);

    void calculateTotals(Product products[], int count);

    int findMostExpensive(const Product products[], int count);

    void sortByTotalDescending(Product products[], int count);

    void writeReport(const Product original[], int count, const std::string& filename);

} 

#endif
