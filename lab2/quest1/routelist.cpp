#include "routelist.hpp"

#include <iostream>
#include <string>

#include "myexception/myexception.hpp"

RouteList::RouteList() : head(nullptr), tail(nullptr), size(0), current_id(0) {
    std::cout << "[RouteList] Вызван конструктор без параметров" << std::endl;
}

RouteList::RouteList(const RouteList& other)
    : head(nullptr), tail(nullptr), size(0), current_id(other.current_id) {
    std::cout << "[RouteList] Вызван конструктор копирования" << std::endl;
    for (Node* cur = other.head; cur != nullptr; cur = cur->next) {
        link_sorted(cur->route);
    }
}

RouteList::~RouteList() {
    std::cout << "[RouteList] Вызван деструктор" << std::endl;
    clear();
}

RouteList& RouteList::operator=(const RouteList& other) {
    if (this != &other) {
        clear();
        current_id = other.current_id;
        for (Node* cur = other.head; cur != nullptr; cur = cur->next) {
            link_sorted(cur->route);
        }
    }
    return *this;
}

void RouteList::clear() {
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head = tail = nullptr;
    size = 0;
}

void RouteList::link_sorted(const ROUTE& route) {
    Node* node = new Node(route);

    // Ищем первый узел, номер которого строго больше нового.
    Node* cur = head;
    while (cur != nullptr && !(route < cur->route)) {
        cur = cur->next;
    }

    if (cur == nullptr) {  // в конец (или список пуст)
        node->prev = tail;
        if (tail != nullptr) tail->next = node;
        else head = node;
        tail = node;
    } else {  // перед cur
        node->next = cur;
        node->prev = cur->prev;
        if (cur->prev != nullptr) cur->prev->next = node;
        else head = node;
        cur->prev = node;
    }
    ++size;
}

void RouteList::unlink(Node* node) {
    if (node->prev != nullptr) node->prev->next = node->next;
    else head = node->next;
    if (node->next != nullptr) node->next->prev = node->prev;
    else tail = node->prev;
    delete node;
    --size;
}

Node* RouteList::find_node(int id) const {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->route.get_id() == id) return cur;
    }
    return nullptr;
}

void RouteList::insert(const ROUTE& route) {
    ROUTE copy(route);
    copy.set_id(++current_id);
    link_sorted(copy);
}

void RouteList::remove(int id) {
    Node* node = find_node(id);
    if (node == nullptr) throw MyException("Маршрут с id " + std::to_string(id) + " не найден");
    unlink(node);
}

void RouteList::edit(int id, const ROUTE& updated) {
    Node* node = find_node(id);
    if (node == nullptr) throw MyException("Маршрут с id " + std::to_string(id) + " не найден");
    ROUTE copy(updated);
    copy.set_id(id);
    unlink(node);
    link_sorted(copy);
}

void RouteList::print() const {
    if (head == nullptr) {
        std::cout << "Список маршрутов пуст." << std::endl;
        return;
    }
    std::cout << "|   id | № маршр. | Начало | Конец |" << std::endl;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        std::cout << cur->route << std::endl;
    }
}

void RouteList::print_by_num(int num) const {
    std::cout << "|   id | № маршр. | Начало | Конец |" << std::endl;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->route.get_num() == num) std::cout << cur->route << std::endl;
    }
}

std::size_t RouteList::count_by_num(int num) const {
    std::size_t count = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->route.get_num() == num) ++count;
    }
    return count;
}

int RouteList::first_id_by_num(int num) const {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->route.get_num() == num) return cur->route.get_id();
    }
    return -1;
}

bool RouteList::contains_id(int id) const { return find_node(id) != nullptr; }

const ROUTE& RouteList::get(int id) const {
    Node* node = find_node(id);
    if (node == nullptr) throw MyException("Маршрут с id " + std::to_string(id) + " не найден");
    return node->route;
}

std::size_t RouteList::get_size() const { return size; }
