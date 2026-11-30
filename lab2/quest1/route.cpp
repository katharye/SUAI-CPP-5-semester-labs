#include "route.hpp"

#include <iomanip>
#include <stdexcept>

#include "myexception/myexception.hpp"

ROUTE::ROUTE() : start(""), end(""), num(0), id(0) {
    std::cout << "[ROUTE] Вызван конструктор без параметров" << std::endl;
}

ROUTE::ROUTE(const std::string& s, const std::string& e, int n) : start(""), end(""), num(0), id(0) {
    set_start(s);
    set_end(e);
    set_num(n);
    std::cout << "[ROUTE] Вызван конструктор с параметрами (маршрут №" << num << ")" << std::endl;
}

ROUTE::ROUTE(const ROUTE& other)
    : start(other.start), end(other.end), num(other.num), id(other.id) {
    std::cout << "[ROUTE] Вызван конструктор копирования (маршрут №" << num << ")" << std::endl;
}

ROUTE::~ROUTE() {
    std::cout << "[ROUTE] Вызван деструктор (маршрут №" << num << ")" << std::endl;
}

ROUTE& ROUTE::operator=(const ROUTE& other) {
    if (this != &other) {
        start = other.start;
        end = other.end;
        num = other.num;
        id = other.id;
    }
    return *this;
}

const std::string& ROUTE::get_start() const { return start; }
const std::string& ROUTE::get_end() const { return end; }
int ROUTE::get_num() const { return num; }
int ROUTE::get_id() const { return id; }

void ROUTE::set_start(const std::string& s) {
    if (s.empty()) throw MyException("Название начального пункта не может быть пустым");
    start = s;
}

void ROUTE::set_end(const std::string& e) {
    if (e.empty()) throw MyException("Название конечного пункта не может быть пустым");
    end = e;
}

void ROUTE::set_num(int n) {
    if (n <= 0) throw MyException("Номер маршрута должен быть положительным числом");
    num = n;
}

void ROUTE::set_id(int i) { id = i; }

bool ROUTE::operator<(const ROUTE& other) const { return num < other.num; }

std::istream& operator>>(std::istream& in, ROUTE& route) {
    std::string s, e, n;
    std::getline(in, s);
    std::getline(in, e);
    std::getline(in, n);
    if (!in) throw MyException("Ошибка ввода: не удалось прочитать данные маршрута");

    int value = 0;
    try {
        std::size_t pos = 0;
        value = std::stoi(n, &pos);
        if (pos != n.size()) throw std::invalid_argument("trailing");
    } catch (const std::exception&) {
        throw MyException("Номер маршрута должен быть целым числом");
    }

    // Сначала проверяем всё, чтобы не испортить объект при ошибке.
    if (s.empty()) throw MyException("Название начального пункта не может быть пустым");
    if (e.empty()) throw MyException("Название конечного пункта не может быть пустым");
    if (value <= 0) throw MyException("Номер маршрута должен быть положительным числом");

    route.set_start(s);
    route.set_end(e);
    route.set_num(value);
    return in;
}

std::ostream& operator<<(std::ostream& out, const ROUTE& route) {
    out << "| " << std::setw(4) << route.id << " | " << std::setw(8) << route.num << " | "
        << route.start << " | " << route.end << " |";
    return out;
}
