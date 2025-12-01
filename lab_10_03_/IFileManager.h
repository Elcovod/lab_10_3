#pragma once
#include <string>
#include <vector>
#include "Product.h"

namespace FileManager {
	void writeToFile(std::string file_name, const std::vector<Product>& list);
	void readFromFile(std::string file_name, std::vector<Product>& list);
}