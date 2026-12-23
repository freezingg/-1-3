
#ifndef TREE_H
#define TREE_H
#include "istructure.h"
#include "node.h"
#include <string>
#include <vector>
 
class FullBinaryTree : public IStructure {
    TreeNode* root_ = nullptr;
    std::vector<std::string> insertionOrder_;
    static void destroy(TreeNode* node);
    static bool isFullNode(const TreeNode* node);
    static void collectLeaves(const TreeNode* node, std::vector<std::string>& out);
    static std::string render(const TreeNode* node);
public:
    ~FullBinaryTree();
    std::string type() const override { return "T"; }
    void insert(const std::string& value);
    bool contains(const std::string& value) const;
    bool isFull() const;
    std::string print() const override;
    std::vector<std::string> values() const override;
    std::vector<std::string> insertions() const { return insertionOrder_; }
};
#endif

