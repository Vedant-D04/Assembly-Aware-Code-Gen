#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

struct Node {
    char data;
    int freq;
    Node* left;
    Node* right;

    Node(char data, int freq) : data(data), freq(freq), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

int huffmanCodingLength(const string& S) {
    unordered_map<char, int> freqMap;
    for (char c : S) {
        freqMap[c]++;
    }

    priority_queue<Node*, vector<Node*>, Compare> minHeap;
    for (auto& pair : freqMap) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    while (minHeap.size() != 1) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();

        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        minHeap.push(newNode);
    }

    Node* root = minHeap.top();
    int totalLength = 0;

    function<void(Node*, int)> calculateLength = [&](Node* node, int depth) {
        if (!node) return;
        if (node->data != '$') {
            totalLength += node->freq * depth;
        }
        calculateLength(node->left, depth + 1);
        calculateLength(node->right, depth + 1);
    };

    calculateLength(root, 0);

    // Clean up memory
    function<void(Node*)> deleteTree = [&](Node* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    };
    deleteTree(root);

    return totalLength;
}

int main() {
    string S;
    cin >> S;
    cout << huffmanCodingLength(S) << endl;
    return 0;
}
