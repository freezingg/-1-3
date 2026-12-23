#include "array.h"
#include "slist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <unordered_map>

using Registry = std::unordered_map<std::string, std::unique_ptr<IStructure>>;

template <class T>
T* get(Registry& r, const std::string& name, const std::string& code) {
    auto it = r.find(name);
    if (it == r.end()) {
        auto p = std::make_unique<T>();
        T* raw = p.get();
        r[name] = std::move(p);
        return raw;
    }
    T* p = dynamic_cast<T*>(it->second.get());
    if (!p) throw std::runtime_error("Имя уже используется структурой другого типа");
    return p;
}

void save(const std::string& file, const Registry& r) {
    std::ofstream out(file);
    if (!out) throw std::runtime_error("Не удалось записать файл данных");
    for (const auto& e : r) {
        auto vals = e.second->values();
        if (const auto* t = dynamic_cast<const FullBinaryTree*>(e.second.get()))
            vals = t->insertions();
        out << e.second->type() << ' ' << std::quoted(e.first) << ' ' << vals.size();
        for (const auto& v : vals) out << ' ' << std::quoted(v);
        out << '\n';
    }
}

void load(const std::string& file, Registry& r) {
    std::ifstream in(file);
    if (!in) return;
    std::string type, name;
    while (in >> type >> std::quoted(name)) {
        std::size_t count = 0;
        if (!(in >> count)) break;
        std::vector<std::string> vals(count);
        for (auto& v : vals) in >> std::quoted(v);
        if (type == "M") { auto* p = get<DynamicArray>(r, name, type); for (auto& v : vals) p->push(v); }
        else if (type == "F") { auto* p = get<SinglyList>(r, name, type); for (auto& v : vals) p->pushBack(v); }
        else if (type == "L") { auto* p = get<DoublyList>(r, name, type); for (auto& v : vals) p->pushBack(v); }
        else if (type == "S") { auto* p = get<Stack>(r, name, type); for (auto& v : vals) p->push(v); }
        else if (type == "Q") { auto* p = get<Queue>(r, name, type); for (auto& v : vals) p->push(v); }
        else if (type == "T") { auto* p = get<FullBinaryTree>(r, name, type); for (auto& v : vals) p->insert(v); }
    }
}

std::size_t number(const std::string& s) {
    std::size_t pos = 0;
    auto n = std::stoull(s, &pos);
    if (pos != s.size()) throw std::runtime_error("Ожидался целый неотрицательный индекс");
    return static_cast<std::size_t>(n);
}

std::string run(const std::string& query, Registry& r) {
    std::istringstream in(query);
    std::vector<std::string> a;
    std::string token;
    while (in >> token) a.push_back(token);
    if (a.empty()) return "Пустая команда";
    auto need = [&](std::size_t n) {
        if (a.size() < n) throw std::runtime_error("Недостаточно аргументов команды");
    };
    const std::string& c = a[0];

    // Массив
    if (c == "MCREATE") { need(2); get<DynamicArray>(r, a[1], "M"); return "OK"; }
    if (c == "MPUSH") {
        need(3);
        auto* arr = get<DynamicArray>(r, a[1], "M");
        if (a.size() >= 4) return arr->insertAt(number(a[2]), a[3]) ? "OK" : "Индекс вне диапазона";
        arr->push(a[2]); return "OK";
    }
    if (c == "MPUSHAT") { need(4); return get<DynamicArray>(r, a[1], "M")->insertAt(number(a[2]), a[3]) ? "OK" : "Индекс вне диапазона"; }
    if (c == "MGET") { need(3); std::string v; return get<DynamicArray>(r, a[1], "M")->get(number(a[2]), v) ? v : "Индекс вне диапазона"; }
    if (c == "MDEL") { need(3); return get<DynamicArray>(r, a[1], "M")->erase(number(a[2])) ? "OK" : "Индекс вне диапазона"; }
    if (c == "MSET") { need(4); return get<DynamicArray>(r, a[1], "M")->set(number(a[2]), a[3]) ? "OK" : "Индекс вне диапазона"; }
    if (c == "MLEN") { need(2); return std::to_string(get<DynamicArray>(r, a[1], "M")->length()); }

    // Общий PRINT
    if (c == "PRINT") {
        need(2);
        auto it = r.find(a[1]);
        if (it == r.end()) return "Структура не найдена";
        return it->second->print();
    }

    // Односвязный
    if (c == "FPRINTB") { need(2); return get<SinglyList>(r, a[1], "F")->printReverse(); }
    if (c == "FPRINT") { need(2); return get<SinglyList>(r, a[1], "F")->print(); }
    if (c == "FPUSH") { need(3); get<SinglyList>(r, a[1], "F")->pushBack(a[2]); return "OK"; }
    if (c == "FADDH") { need(3); get<SinglyList>(r, a[1], "F")->pushFront(a[2]); return "OK"; }
    if (c == "FADDB" || c == "FADDA") {
        need(4); auto* p = get<SinglyList>(r, a[1], "F");
        bool ok = (c == "FADDB") ? p->insertBefore(a[2], a[3]) : p->insertAfter(a[2], a[3]);
        return ok ? "OK" : "Элемент-ориентир не найден";
    }
    if (c == "FDELH") { need(2); return get<SinglyList>(r, a[1], "F")->popFront() ? "OK" : "Список пуст"; }
    if (c == "FDELB" || c == "FDELA") {
        need(3); auto* p = get<SinglyList>(r, a[1], "F");
        bool ok = (c == "FDELB") ? p->deleteBefore(a[2]) : p->deleteAfter(a[2]);
        return ok ? "OK" : "Ориентир не найден";
    }
    if (c == "FDEL") {
        need(2); auto* p = get<SinglyList>(r, a[1], "F");
        if (a.size() == 2) return p->popBack() ? "OK" : "Список пуст";
        return p->eraseValue(a[2]) ? "OK" : "Элемент не найден";
    }
    if (c == "FGET") { need(3); return get<SinglyList>(r, a[1], "F")->find(a[2]) ? "TRUE" : "FALSE"; }

    // Двусвязный
    if (c == "LPRINTB") { need(2); return get<DoublyList>(r, a[1], "L")->printBackward(); }
    if (c == "LPRINT") { need(2); return get<DoublyList>(r, a[1], "L")->print(); }
    if (c == "LPUSH") { need(3); get<DoublyList>(r, a[1], "L")->pushBack(a[2]); return "OK"; }
    if (c == "LADDH") { need(3); get<DoublyList>(r, a[1], "L")->pushFront(a[2]); return "OK"; }
    if (c == "LADDB" || c == "LADDA") {
        need(4); auto* p = get<DoublyList>(r, a[1], "L");
        bool ok = (c == "LADDB") ? p->insertBefore(a[2], a[3]) : p->insertAfter(a[2], a[3]);
        return ok ? "OK" : "Элемент-ориентир не найден";
    }
    if (c == "LDELH") { need(2); return get<DoublyList>(r, a[1], "L")->popFront() ? "OK" : "Список пуст"; }
    if (c == "LDELB" || c == "LDELA") {
        need(3); auto* p = get<DoublyList>(r, a[1], "L");
        bool ok = (c == "LDELB") ? p->deleteBefore(a[2]) : p->deleteAfter(a[2]);
        return ok ? "OK" : "Ориентир не найден";
    }
    if (c == "LDEL") {
        need(2); auto* p = get<DoublyList>(r, a[1], "L");
        if (a.size() == 2) return p->popBack() ? "OK" : "Список пуст";
        return p->eraseValue(a[2]) ? "OK" : "Элемент не найден";
    }
    if (c == "LGET") { need(3); return get<DoublyList>(r, a[1], "L")->find(a[2]) ? "TRUE" : "FALSE"; }

    // Стек
    if (c == "SPUSH") { need(3); get<Stack>(r, a[1], "S")->push(a[2]); return "OK"; }
    if (c == "SPOP" || c == "SPEEK") {
        need(2); auto* p = get<Stack>(r, a[1], "S"); std::string v;
        bool ok = (c == "SPOP") ? p->pop(v) : p->peek(v);
        return ok ? v : "Стек пуст";
    }
    if (c == "SPRINT") { need(2); return get<Stack>(r, a[1], "S")->print(); }

    // Очередь
    if (c == "QPUSH") { need(3); get<Queue>(r, a[1], "Q")->push(a[2]); return "OK"; }
    if (c == "QPOP" || c == "QPEEK") {
        need(2); auto* p = get<Queue>(r, a[1], "Q"); std::string v;
        bool ok = (c == "QPOP") ? p->pop(v) : p->peek(v);
        return ok ? v : "Очередь пуста";
    }
    if (c == "QPRINT") { need(2); return get<Queue>(r, a[1], "Q")->print(); }

    // Дерево (Full Binary Tree)
    if (c == "TINSERT") { need(3); get<FullBinaryTree>(r, a[1], "T")->insert(a[2]); return "OK"; }
    if (c == "TGET") { need(3); return get<FullBinaryTree>(r, a[1], "T")->contains(a[2]) ? "TRUE" : "FALSE"; }
    if (c == "TCHECK") { need(2); return get<FullBinaryTree>(r, a[1], "T")->isFull() ? "TRUE - Full Binary Tree" : "FALSE"; }
    if (c == "TPRINT") { need(2); return get<FullBinaryTree>(r, a[1], "T")->print(); }

    throw std::runtime_error("Неизвестная команда: " + c);
}

int main(int argc, char** argv) {
    std::string file = "file.data", query;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) file = argv[++i];
        else if (arg == "--query" && i + 1 < argc) query = argv[++i];
    }
    if (query.empty()) {
        std::cerr << "Использование: ./lab1 --file file.data --query 'КОМАНДА аргументы'\n";
        return 1;
    }
    try {
        Registry registry;
        load(file, registry);
        std::string result = run(query, registry);
        save(file, registry);
        std::cout << "-> " << result << '\n';
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << '\n';
        return 2;
    }
    return 0;
}
