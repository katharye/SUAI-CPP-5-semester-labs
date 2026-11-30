#pragma once
#include <cstddef>

#include "node.hpp"
#include "route.hpp"

// Двусвязный список маршрутов, упорядоченный по номеру маршрута.
class RouteList {
    Node* head;
    Node* tail;
    std::size_t size;
    int current_id;

    void link_sorted(const ROUTE& route);  // вставка с сохранением порядка (id не меняет)
    void unlink(Node* node);               // удаление узла
    Node* find_node(int id) const;
    void clear();

public:
    RouteList();
    RouteList(const RouteList& other);
    ~RouteList();

    RouteList& operator=(const RouteList& other);

    void insert(const ROUTE& route);                 // добавляет, назначая новый id
    void remove(int id);                             // удаляет по id
    void edit(int id, const ROUTE& updated);         // заменяет данные, перестраивая порядок
    void print() const;                              // таблица всех маршрутов
    void print_by_num(int num) const;                // таблица маршрутов с данным номером
    std::size_t count_by_num(int num) const;
    int first_id_by_num(int num) const;              // id первого маршрута с номером или -1
    bool contains_id(int id) const;
    const ROUTE& get(int id) const;
    std::size_t get_size() const;
};
