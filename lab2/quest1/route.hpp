#pragma once
#include <iostream>
#include <string>

class ROUTE {
    std::string start;  // начальный пункт
    std::string end;    // конечный пункт
    int num;            // номер маршрута
    int id;             // уникальный id внутри списка

public:
    ROUTE();
    ROUTE(const std::string& start, const std::string& end, int num);
    ROUTE(const ROUTE& other);
    ~ROUTE();

    ROUTE& operator=(const ROUTE& other);

    const std::string& get_start() const;
    const std::string& get_end() const;
    int get_num() const;
    int get_id() const;

    void set_start(const std::string& start);
    void set_end(const std::string& end);
    void set_num(int num);
    void set_id(int id);

    bool operator<(const ROUTE& other) const;

    // Ввод: три строки подряд — начальный пункт, конечный пункт, номер.
    friend std::istream& operator>>(std::istream& in, ROUTE& route);
    // Вывод одной строки таблицы.
    friend std::ostream& operator<<(std::ostream& out, const ROUTE& route);
};
