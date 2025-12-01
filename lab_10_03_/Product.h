#pragma once
#include <string>

struct Product {
	std::string name;
	std::string store_name;
	double price;
	double quantity;
	std::string unit; //одиниц€ вим≥рюванн€ (упаковки, кг, шт)
};
