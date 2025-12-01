#include "IFileManager.h"
#include <fstream>
#include <iostream>

namespace FileManager {
    void writeToFile(std::string file_name, const std::vector<Product>& list) {
        std::ofstream file(file_name);
        if (file.is_open()) {
            // Спочатку записуємо кількість елементів
            file << list.size() << std::endl;
            for (const auto& p : list) {
                // Записуємо дані, розділені новими рядками або пробілами (якщо в назвах немає пробілів)
                // Для надійності, якщо в назвах є пробіли, краще писати кожен рядок окремо
                file << p.name << std::endl;
                file << p.store_name << std::endl;
                file << p.price << " " << p.quantity << std::endl;
                file << p.unit << std::endl;
            }
            file.close();
            std::cout << "Дані успішно збережено у " << file_name << std::endl;
        }
        else {
            std::cout << "Помилка відкриття файлу для запису.\n";
        }
    }

    void readFromFile(std::string file_name, std::vector<Product>& list) {
        std::ifstream file(file_name);
        if (file.is_open()) {
            size_t size;
            file >> size;
            file.ignore(); // Пропускаємо перехід на новий рядок після числа

            list.clear(); // Очищаємо поточний список
            for (size_t i = 0; i < size; i++) {
                Product p;
                std::getline(file, p.name);
                std::getline(file, p.store_name);
                file >> p.price >> p.quantity;
                file.ignore();
                std::getline(file, p.unit);

                list.push_back(p);
            }
            file.close();
            std::cout << "Дані успішно завантажено з " << file_name << std::endl;
        }
        else {
            std::cout << "Помилка відкриття файлу для зчитування.\n";
        }
    }
}