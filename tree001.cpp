#include <iostream>
#include <set> // multiset is defined here

int main() {
    // 1. Implementation/Declaration
    // Internally, this creates a balanced Red-Black Tree.
    std::multiset<int> tree;

    // 2. Insertion (O(log N))
    tree.insert(10);
    tree.insert(5);
    tree.insert(20);
    tree.insert(5); // Duplicate allowed

    // 3. Traversal (In-order traversal is automatic)
    // Elements are printed in sorted order: 5, 5, 10, 20
    for (int x : tree) {
        std::cout << x << " ";
    }

    return 0;
}

