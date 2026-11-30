#pragma once
#include <iostream>

#include "route.hpp"

struct Node {
    ROUTE route;
    Node* next;
    Node* prev;

    Node() : route(), next(nullptr), prev(nullptr) {
        std::cout << "[Node] Вызван конструктор без параметров" << std::endl;
    }

    explicit Node(const ROUTE& r) : route(r), next(nullptr), prev(nullptr) {
        std::cout << "[Node] Вызван конструктор с параметрами (маршрут №" << r.get_num() << ")"
                  << std::endl;
    }

    Node(const Node& other) : route(other.route), next(nullptr), prev(nullptr) {
        std::cout << "[Node] Вызван конструктор копирования" << std::endl;
    }

    ~Node() {
        std::cout << "[Node] Вызван деструктор (маршрут №" << route.get_num() << ")" << std::endl;
    }
};
