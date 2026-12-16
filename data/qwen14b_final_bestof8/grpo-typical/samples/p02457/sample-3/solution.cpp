#include <iostream>
#include <vector>
#include <algorithm>

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
public:
    AVLTree() : root(nullptr) {}

    void insert(int key) {
        root = insert(root, key);
    }

    bool find(int key) {
        return find(root, key);
    }

    void erase(int key) {
        root = erase(root, key);
    }

    void rangeDump(int L, int R) {
        std::vector<int> result;
        rangeDump(root, L, R, result);
        for (int num : result) {
            std::cout << num << '\n';
        }
    }

    int size() const {
        return getSize(root);
    }

private:
    Node* root;

    int getHeight(Node* node) const {
        return node ? node->height : 0;
    }

    int getBalance(Node* node) const {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);

        if (key < node->key) {
            node->left = insert(node->left, key);
        } else if (key > node->key) {
            node->right = insert(node->right, key);
        } else {
            return node; // Duplicate keys not allowed
        }

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key) {
            return rightRotate(node);
        }

        if (balance < -1 && key > node->right->key) {
            return leftRotate(node);
        }

        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    bool find(Node* node, int key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return find(node->left, key);
        return find(node->right, key);
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    Node* erase(Node* node, int key) {
        if (!node) return node;

        if (key < node->key) {
            node->left = erase(node->left, key);
        } else if (key > node->key) {
            node->right = erase(node->right, key);
        } else {
            if ((node->left == nullptr) || (node->right == nullptr)) {
                Node* temp = node->left ? node->left : node->right;

                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }

                delete temp;
            } else {
                Node* temp = minValueNode(node->right);
                node->key = temp->key;
                node->right = erase(node->right, temp->key);
            }
        }

        if (node == nullptr) return node;

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void rangeDump(Node* node, int L, int R, std::vector<int>& result) const {
        if (!node) return;
        if (node->key > R) rangeDump(node->left, L, R, result);
        else if (node->key < L) rangeDump(node->right, L, R, result);
        else {
            rangeDump(node->left, L, R, result);
            result.push_back(node->key);
            rangeDump(node->right, L, R, result);
        }
    }

    int getSize(Node* node) const {
        if (!node) return 0;
        return 1 + getSize(node->left) + getSize(node->right);
    }
};

int main() {
    AVLTree S;
    int q;
    std::cin >> q;
    for (int i = 0; i < q; i++) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << '\n';
        }
        if (t == 1) {
            int x;
            std::cin >> x;
            std::cout << (S.find(x) ? 1 : 0) << '\n';
        }
        if (t == 2) {
            int x;
            std::cin >> x;
            S.erase(x);
        }
        if (t == 3) {
            int L, R;
            std::cin >> L >> R;
            S.rangeDump(L, R);
        }
    }
}
