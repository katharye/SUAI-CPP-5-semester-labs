#pragma once
#include <exception>
#include <string>

// Общий класс исключений программы: хранит текст, поясняющий ошибку.
class MyException : public std::exception {
    std::string message;

public:
    explicit MyException(const std::string& msg);
    const char* what() const noexcept override;
};
