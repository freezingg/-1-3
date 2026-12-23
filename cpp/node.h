#ifndef NODE_H
#define NODE_H
#include <string>
 
struct ListNode {
    std::string value;
    ListNode* next;
    ListNode* prev;
    explicit ListNode(const std::string& v) : value(v), next(nullptr), prev(nullptr) {}
};
 
struct TreeNode {
    std::string value; // Значение хранится в листе; внутренний узел не содержит значения.
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(const std::string& v) : value(v), left(nullptr), right(nullptr) {}
};
#endif

