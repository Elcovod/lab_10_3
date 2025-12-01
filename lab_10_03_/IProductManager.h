#pragma once
#include <vector>
#include <string>
#include "Product.h"

namespace ProductManager {
	Product createProduct(std::string name, std::string store, double price, double quantity, std::string unit);

	void deleteProduct(std::vector<Product>& list, int index);
	void editProduct(std::vector<Product>& list, int index);

	void sortByName(std::vector<Product>& list);
	void sortByStore(std::vector<Product>& list);

	std::vector<Product> searchByName(const std::vector<Product>& list, std::string quary);
	std::vector<Product> searchByStore(const std::vector<Product>& list, std::string quary);
}