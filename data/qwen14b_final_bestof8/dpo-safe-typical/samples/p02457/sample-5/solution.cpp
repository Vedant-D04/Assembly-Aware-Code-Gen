#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node* parent;
};

class Set {
private:
    Node* root;
    Node* nil;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil) {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nil) {
            root = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nil) {
            x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == nil) {
            root = x;
        } else if (y == y->parent->right) {
            y->parent->right = x;
        } else {
            y->parent->left = x;
        }
        x->right = y;
        y->parent = x;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == true) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == true) {
                    z->parent->color = false;
                    y->color = false;
                    z->parent->parent->color = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = false;
                    z->parent->parent->color = true;
                    rightRotate(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == true) {
                    z->parent->color = false;
                    y->color = false;
                    z->parent->parent->color = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = false;
                    z->parent->parent->color = true;
                    leftRotate(z->parent->parent);
                }
            }
            if (z == root) {
                break;
            }
        }
        root->color = false;
    }

    void insert(int key) {
        Node* z = new Node{key, nil, nil, nil};
        Node* y = nil;
        Node* x = root;
        while (x != nil) {
            y = x;
            if (z->key < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }
        z->parent = y;
        if (y == nil) {
            root = z;
        } else if (z->key < y->key) {
            y->left = z;
        } else {
            y->right = z;
        }
        z->left = nil;
        z->right = nil;
        z->color = true;
        insertFixup(z);
    }

    Node* treeMinimum(Node* x) {
        while (x->left != nil) {
            x = x->left;
        }
        return x;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == nil) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    void deleteFixup(Node* x) {
        while (x != root && x->color == false) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;
                if (w->color == true) {
                    w->color = false;
                    x->parent->color = true;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == false && w->right->color == false) {
                    w->color = true;
                    x = x->parent;
                } else {
                    if (w->right->color == false) {
                        w->left->color = false;
                        w->color = true;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = false;
                    w->right->color = false;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;
                if (w->color == true) {
                    w->color = false;
                    x->parent->color = true;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == false && w->left->color == false) {
                    w->color = true;
                    x = x->parent;
                } else {
                    if (w->left->color == false) {
                        w->right->color = false;
                        w->color = true;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = false;
                    w->left->color = false;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = false;
    }

    void erase(int key) {
        Node* z = root;
        while (z != nil && z->key != key) {
            if (key < z->key) {
                z = z->left;
            } else {
                z = z->right;
            }
        }
        if (z == nil) {
            return;
        }
        Node* y = z;
        bool yOriginalColor = y->color;
        Node* x;
        if (z->left == nil) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nil) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = treeMinimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (yOriginalColor == false) {
            deleteFixup(x);
        }
    }

    void inorderTraversal(Node* node, vector<int>& result, int L, int R) {
        if (node != nil) {
            inorderTraversal(node->left, result, L, R);
            if (node->key >= L && node->key <= R) {
                result.push_back(node->key);
            }
            inorderTraversal(node->right, result, L, R);
        }
    }

public:
    Set() : root(nil), nil(new Node{0, nullptr, nullptr, nullptr}) {}

    ~Set() {
        clear();
        delete nil;
    }

    void clear() {
        // Implement if needed
    }

    void insert(int key) {
        insert(key);
    }

    int find(int key) {
        Node* z = root;
        while (z != nil && z->key != key) {
            if (key < z->key) {
                z = z->left;
            } else {
                z = z->right;
            }
        }
        return (z != nil) ? 1 : 0;
    }

    void erase(int key) {
        erase(key);
    }

    void dump(int L, int R) {
        vector<int> result;
        inorderTraversal(root, result, L, R);
        for (int num : result) {
            cout << num << '\n';
        }
    }
};

int main() {
    Set S;
    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int t;
        cin >> t;
        if (t == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        } else if (t == 1) {
            int x;
            cin >> x;
            cout << S.find(x) << '\n';
        } else if (t == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else if (t == 3) {
            int L, R;
            cin >> L >> R;
            S.dump(L, R);
        }
    }
}
