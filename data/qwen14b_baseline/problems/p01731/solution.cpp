#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Post {
    int parent;
    string message;
};

void printTree(const vector<Post>& posts, int current, int depth) {
    if (current >= posts.size()) return;
    for (int i = 0; i < depth; ++i) cout << '.';
    cout << posts[current].message << endl;
    for (size_t i = 0; i < posts.size(); ++i) {
        if (posts[i].parent == current) {
            printTree(posts, i, depth + 1);
        }
    }
}

int main() {
    int n;
    cin >> n;
    vector<Post> posts(n);
    for (int i = 0; i < n; ++i) {
        cin >> posts[i].parent >> posts[i].message;
    }
    printTree(posts, 0, 0);
    return 0;
}
