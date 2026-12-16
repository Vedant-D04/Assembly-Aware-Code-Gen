#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;
const int MAX_N = 2e5 + 10;
const int ALPHABET_SIZE = 26;

struct TrieNode {
    vector<TrieNode*> children;
    int count[ALPHABET_SIZE];

    TrieNode() : children(ALPHABET_SIZE), count{0} {}
};

TrieNode* root = new TrieNode();

void insert(string& s) {
    TrieNode* node = root;
    for (char c : s) {
        if (!node->children[c - 'a']) {
            node->children[c - 'a'] = new TrieNode();
        }
        node = node->children[c - 'a'];
        ++node->count[c - 'a'];
    }
}

int query(TrieNode* node, int start, int end) {
    int result = 0;
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        if (node->children[i]) {
            int left = start, right = end;
            while (left <= right) {
                int mid = (left + right) / 2;
                if (query(node->children[i], left, mid) >= (mid - left + 1)) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }
            result = (result + (right - left + 1) * node->children[i]->count[i]) % MOD;
        }
    }
    return result;
}

int main() {
    string S;
    cin >> S;
    int l, r;
    cin >> l >> r;

    insert(S);
    long long ans[MAX_N] = {0};
    for (int i = 0; i < 1000000000000000000; ++i) {
        string temp = S;
        for (int j = 0; j < S.size(); ++j) {
            temp += S[j];
        }
        insert(temp);
    }

    for (int i = 0; i < 26; ++i) {
        ans[i] = query(root, l - 1, r - 1);
    }

    for (int i = 0; i < 26; ++i) {
        cout << ans[i] << " ";
    }
    cout << endl;

    delete root;
    return 0;
}
