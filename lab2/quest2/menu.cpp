#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "myexception/myexception.hpp"

bool filter_word(const std::string& word);

// Убирает знаки препинания по краям слова.
static std::string strip(const std::string& word) {
    std::size_t b = 0, e = word.size();
    while (b < e && !std::isalpha(static_cast<unsigned char>(word[b]))) ++b;
    while (e > b && !std::isalpha(static_cast<unsigned char>(word[e - 1]))) --e;
    return word.substr(b, e - b);
}

void quest2_menu() {
    std::cout << "\n=== Задание 2: слова на гласную и с гласной на конце ===\n"
              << "Введите путь к файлу с английским текстом: ";
    std::string path;
    if (!std::getline(std::cin, path)) throw MyException("Ввод прерван (конец потока)");

    std::ifstream file(path);
    if (!file.is_open()) throw MyException("Не удалось открыть файл \"" + path + "\"");

    std::stringstream buffer;  // строковый поток с содержимым файла
    buffer << file.rdbuf();
    if (file.bad()) throw MyException("Ошибка чтения файла \"" + path + "\"");

    std::string raw;
    int found = 0;
    std::cout << "Подходящие слова:" << std::endl;
    while (buffer >> raw) {  // поток сам делит текст по пробельным символам
        std::string word = strip(raw);
        if (filter_word(word)) {
            std::cout << word << std::endl;
            ++found;
        }
    }
    if (found == 0) std::cout << "Подходящих слов не найдено." << std::endl;
}
