#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Node {
    std::string name;
    // Custom comparator to sort children by their name
    struct NodeCompare {
        bool operator()(const Node* lhs, const Node* rhs) const {
            return lhs->name < rhs->name;
        }
    };
    std::multiset<Node*, NodeCompare> children;

    Node(std::string n) : name(n) {}

    // Helper to add a child
    void addChild(Node* child) {
        children.insert(child);
    }
};

/**
 * Prints the tree in a terminal-friendly ASCII format.
 * @param prefix The string prefix for current lines (to draw vertical bars)
 * @param node The current node to print
 * @param isLast Boolean to check if the node is the last child of its parent
 */
void printTree(const std::string& prefix, const Node* node, bool isLast) {
    if (!node) return;

    std::cout << prefix << (isLast ? "└── " : "├── ") << node->name << std::endl;

    // Update prefix for children
    std::string newPrefix = prefix + (isLast ? "    " : "│   ");

    auto it = node->children.begin();
    for (size_t i = 0; i < node->children.size(); ++i) {
        bool lastChild = (i == node->children.size() - 1);
        printTree(newPrefix, *it, lastChild);
        ++it;
    }
}

int main() {
    // 1. Create Nodes
    Node* root = new Node("Root");
    Node* app = new Node("Applications");
    Node* usr = new Node("User");
    Node* bin = new Node("Bin");

    // 2. Build Hierarchy (Inserts into multiset)
    root->addChild(usr);
    root->addChild(app);
    root->addChild(bin);

    usr->addChild(new Node("Desktop"));
    usr->addChild(new Node("Downloads"));
    app->addChild(new Node("Chrome"));
    app->addChild(new Node("VSCode"));

    // 3. Print ASCII Graphic
    std::cout << "Hierarchical Tree Structure:" << std::endl;
    printTree("", root, true);

    return 0;
}

