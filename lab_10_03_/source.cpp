#include <iostream>
#include <vector>
#include <Windows.h>
#include "Product.h"
#include "IProductManager.h"
#include "IFileManager.h"
#include "IMenu.h"

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::vector<Product> products;
    std::string filename;
    int choice;

    while (true) {
        Menu::printMainMenu();
        std::cout << "Ваш вибір: ";
        std::cin >> choice;

        switch (choice) {
        case 1: { // Додавання
            std::string name, store, unit;
            double price, quantity;
            Menu::inputData(name, store, price, quantity, unit);
            products.push_back(ProductManager::createProduct(name, store, price, quantity, unit));
            break;
        }
        case 2: { // Видалення
            if (products.empty()) {
                std::cout << "Список порожній.\n";
                break;
            }
            Menu::printTable(products);
            int index;
            std::cout << "Введіть номер для видалення: ";
            std::cin >> index;
            ProductManager::deleteProduct(products, index - 1);
            break;
        }
        case 3: { // Редагування
            if (products.empty()) {
                std::cout << "Список порожній.\n";
                break;
            }
            Menu::printTable(products);
            int index;
            std::cout << "Введіть номер для редагування: ";
            std::cin >> index;
            ProductManager::editProduct(products, index - 1);
            break;
        }
        case 4: // Сортування за назвою товару
            ProductManager::sortByName(products);
            std::cout << "Відсортовано за назвою товару.\n";
            Menu::printTable(products);
            break;
        case 5: // Сортування за магазином
            ProductManager::sortByStore(products);
            std::cout << "Відсортовано за назвою магазину.\n";
            Menu::printTable(products);
            break;
        case 6: { // Пошук за товаром
            std::string query;
            std::cin.ignore();
            std::cout << "Введіть назву товару для пошуку: ";
            std::getline(std::cin, query);
            std::vector<Product> found = ProductManager::searchByName(products, query);
            std::cout << "\nРезультати пошуку:\n";
            Menu::printTable(found);
            break;
        }
        case 7: { // Пошук за магазином
            std::string query;
            std::cin.ignore();
            std::cout << "Введіть назву магазину: ";
            std::getline(std::cin, query);
            std::vector<Product> found = ProductManager::searchByStore(products, query);
            std::cout << "\nТовари у магазині '" << query << "':\n";
            Menu::printTable(found);
            break;
        }
        case 8: // Вивід всіх
            Menu::clear();
            Menu::printTable(products);
            break;
        case 9: // Збереження
            std::cout << "Введіть ім'я файлу (напр. data.txt): ";
            std::cin >> filename;
            FileManager::writeToFile(filename, products);
            break;
        case 10: // Завантаження
            std::cout << "Введіть ім'я файлу: ";
            std::cin >> filename;
            FileManager::readFromFile(filename, products);
            break;
        case 0:
            return 0;
        default:
            std::cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
        system("pause"); // Пауза для перегляду результатів перед очищенням або повторним меню
        Menu::clear();
    }
    return 0;
}