#pragma once
#include <string>
#include <vector>
#include "Product.h"

namespace Menu {
    void inputData(std::string& name, std::string& store, double& price, double& quantity, std::string& unit);
    void printMainMenu();
    void clear();
    void printTable(const std::vector<Product>& list);
}