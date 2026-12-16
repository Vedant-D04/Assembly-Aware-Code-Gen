#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct Node {
    int repeat;
    string str;
    Node* next;
};

void parseString(const string& s, Node*& head) {
    head = nullptr;
    Node* current = nullptr;
    int num = 0;
    bool inNumber = false;

    for (char ch : s) {
        if (isdigit(ch)) {
            num = num * 10 + (ch - '0');
            inNumber = true;
        } else if (ch == '(') {
            Node* newNode = new Node{1, "", nullptr};
            if (!head) {
                head = newNode;
            } else {
                current->next = newNode;
            }
            current = newNode;
            inNumber = false;
        } else if (ch == ')') {
            if (inNumber) {
                current->repeat = num;
                num = 0;
                inNumber = false;
            }
        } else {
            if (inNumber) {
                Node* newNode = new Node{num, string(1, ch), nullptr};
                if (!head) {
                    head = newNode;
                } else {
                    current->next = newNode;
                }
                current = newNode;
                num = 0;
                inNumber = false;
            } else {
                if (current) {
                    current->str += ch;
                }
            }
        }
    }
}

int findCharAt(Node* head, int index) {
    while (head) {
        if (index >= head->str.length() * head->repeat) {
            index -= head->str.length() * head->repeat;
        } else {
            int pos = index / head->repeat;
            return head->str[pos];
        }
        head = head->next;
    }
    return 0;
}

void freeList(Node* head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        
        Node* head = nullptr;
        parseString(s, head);
        
        int result = (i < 0) ? 0 : findCharAt(head, i);
        cout << result << '\n';
        
        freeList(head);
    }
    
    return 0;
}
