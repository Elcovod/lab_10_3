#include "IMenu.h"
#include <iostream>
#include <iomanip>
#include <sstream>

namespace Menu {
    void inputData(std::string& name, std::string& store, double& price, double& quantity, std::string& unit) {
        std::cin.ignore(); // Очищення буфера перед getline
        std::cout << "Введіть назву товару: ";
        std::getline(std::cin, name);

        std::cout << "Введіть назву магазину: ";
        std::getline(std::cin, store);

        std::cout << "Введіть ціну (грн): ";
        std::cin >> price;

        std::cout << "Введіть кількість: ";
        std::cin >> quantity;

        std::cin.ignore();
        std::cout << "Введіть одиницю виміру (напр. шт, кг): ";
        std::getline(std::cin, unit);
    }

    void printMainMenu() {
        std::cout << "\n================ МЕНЮ =================\n";
        std::cout << "| 1. Додати товар                     |\n";
        std::cout << "| 2. Видалити товар                   |\n";
        std::cout << "| 3. Редагувати товар                 |\n";
        std::cout << "| 4. Сортувати за назвою товару       |\n";
        std::cout << "| 5. Сортувати за назвою магазину     |\n";
        std::cout << "| 6. Пошук товару за назвою           |\n";
        std::cout << "| 7. Пошук товарів у магазині         |\n";
        std::cout << "| 8. Вивести таблицю (Всі товари)     |\n";
        std::cout << "| 9. Зберегти у файл                  |\n";
        std::cout << "| 10. Завантажити з файлу             |\n";
        std::cout << "| 0. Вихід                            |\n";
        std::cout << "=======================================\n";
    }

    void clear() {
        std::cout << "\033[2J\033[1;1H"; // ANSI escape code (працює в Win10+ та Linux)
    }

    void printTable(const std::vector<Product>& list) {
        if (list.empty()) {
            std::cout << "Список порожній.\n";
            return;
        }

        // Ширина колонок
        int wN = 3;
        int wName = 20;
        int wStore = 15;
        int wPrice = 10;
        int wQty = 15;

        // Розрахунок довжини лінії:
        // |(2) + 3 + |(3) + 20 + |(3) + 15 + |(3) + 10 + |(3) + 15 + |(2) = 79
        std::string line(79, '-');

        // Шапка
        std::cout << line << std::endl;
        std::cout << "| " << std::setw(wN) << "N"
            << " | " << std::left << std::setw(wName) << "Назва товару"
            << " | " << std::left << std::setw(wStore) << "Магазин"
            << " | " << std::right << std::setw(wPrice) << "Ціна"
            << " | " << std::right << std::setw(wQty) << "Кількість" << " |" << std::endl;
        std::cout << line << std::endl;

        // Дані
        for (size_t i = 0; i < list.size(); i++) {
            // Формуємо рядок "100.0 шт", щоб він займав чітко один стовпець
            std::stringstream ss;
            ss << std::fixed << std::setprecision(1) << list[i].quantity << " " << list[i].unit;
            std::string qtyStr = ss.str();

            std::cout << "| " << std::right << std::setw(wN) << i + 1
                << " | " << std::left << std::setw(wName) << list[i].name
                << " | " << std::left << std::setw(wStore) << list[i].store_name
                << " | " << std::right << std::setw(wPrice) << std::fixed << std::setprecision(2) << list[i].price
                << " | " << std::right << std::setw(wQty) << qtyStr
                << " |" << std::endl;
        }
        std::cout << line << std::endl;
    }
}