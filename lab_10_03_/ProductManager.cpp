#include "IProductManager.h"
#include "IMenu.h"
#include <algorithm>
#include <iostream>

namespace ProductManager {

    Product createProduct(std::string name, std::string store, double price, double quantity, std::string unit) {
        Product p;
        p.name = name;
        p.store_name = store;
        p.price = price;
        p.quantity = quantity;
        p.unit = unit;
        return p;
    }

    void deleteProduct(std::vector<Product>& list, int index) {
        if (index >= 0 && index < list.size()) {
            list.erase(list.begin() + index);
            std::cout << "Товар видалено.\n";
        }
        else {
            std::cout << "Невірний індекс.\n";
        }
    }

    void editProduct(std::vector<Product>& list, int index) {
        if (index >= 0 && index < list.size()) {
            std::cout << "Редагування товару #" << index + 1 << "\n";
            // Використовуємо функцію з меню для введення нових даних
            Menu::inputData(list[index].name, list[index].store_name, list[index].price, list[index].quantity, list[index].unit);
            std::cout << "Дані оновлено.\n";
        }
        else {
            std::cout << "Невірний індекс.\n";
        }
    }

    void sortByName(std::vector<Product>& list) {
        // Сортування лямбда-виразом за назвою товару
        std::sort(list.begin(), list.end(), [](const Product& a, const Product& b) {
            return a.name < b.name;
            });
    }

    void sortByStore(std::vector<Product>& list) {
        // Сортування лямбда-виразом за назвою магазину
        std::sort(list.begin(), list.end(), [](const Product& a, const Product& b) {
            return a.store_name < b.store_name;
            });
    }

    std::vector<Product> searchByName(const std::vector<Product>& list, std::string query) {
        std::vector<Product> result;
        for (const auto& p : list) {
            // Шукаємо точне співпадіння або входження (тут зробимо точне для простоти, або можна find)
            if (p.name == query) {
                result.push_back(p);
            }
        }
        return result;
    }

    std::vector<Product> searchByStore(const std::vector<Product>& list, std::string query) {
        std::vector<Product> result;
        for (const auto& p : list) {
            if (p.store_name == query) {
                result.push_back(p);
            }
        }
        return result;
    }
}