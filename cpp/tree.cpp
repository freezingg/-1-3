#include "tree.h"
#include <queue>

FullBinaryTree::~FullBinaryTree() {
    destroy(root_);
}
void FullBinaryTree::destroy(TreeNode* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}
void FullBinaryTree::insert(const std::string& value) {
    insertionOrder_.push_back(value);
    if (!root_) {
        root_ = new TreeNode(value);
        return;
    }

    // Ищем лист на минимальной глубине. Лист превращается во внутренний узел,
    // а его старое значение и новое значение становятся двумя дочерними листьями.
    std::queue<TreeNode*> q;
    q.push(root_);

    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();

        if (!n->left && !n->right) {
            const std::string old = n->value;
            n->value.clear();
            n->left = new TreeNode(old);
            n->right = new TreeNode(value);
            return;
        }

        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
}
bool FullBinaryTree::contains(const std::string& value) const {
    for (const auto& v : values()) {
        if (v == value) return true;
    }
    return false;
}
bool FullBinaryTree::isFull() const {
    return isFullNode(root_);
}
bool FullBinaryTree::isFullNode(const TreeNode* n) {
    if (!n) return true;

    const bool hasLeft = n->left != nullptr;
    const bool hasRight = n->right != nullptr;

    if (hasLeft != hasRight) return false;
    return (!hasLeft) || (isFullNode(n->left) && isFullNode(n->right));
}
void FullBinaryTree::collectLeaves(const TreeNode* n, std::vector<std::string>& out) {
    if (!n) return;
    if (!n->left && !n->right) {
        out.push_back(n->value);
        return;
    }

    collectLeaves(n->left, out);
    collectLeaves(n->right, out);
}
std::vector<std::string> FullBinaryTree::values() const {
    std::vector<std::string> out;
    collectLeaves(root_, out);
    return out;
}
std::string FullBinaryTree::render(const TreeNode* n) {
    if (!n) return "(empty)";
    if (!n->left && !n->right) return n->value;
    return "(" + render(n->left) + ", " + render(n->right) + ")";
}
std::string FullBinaryTree::print() const {
    return render(root_);
}
