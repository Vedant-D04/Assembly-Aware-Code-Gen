#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(vector<Card>& A) {
    bool flag = true;
    while (flag) {
        flag = false;
        for (int j = A.size() - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                flag = true;
            }
        }
    }
}

void selectionSort(vector<Card>& A) {
    for (int i = 0; i < A.size(); ++i) {
        int minj = i;
        for (int j = i; j < A.size(); ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (i != minj) {
            swap(A[i], A[minj]);
        }
    }
}

bool isStable(const vector<Card>& in, const vector<Card>& out) {
    for (int i = 0; i < in.size(); ++i) {
        for (int j = i + 1; j < in.size(); ++j) {
            if (in[i].value == in[j].value) {
                auto it1 = find(out.begin(), out.end(), in[i]);
                auto it2 = find(out.begin(), out.end(), in[j]);
                if (distance(it1, it2) < 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void printCards(const vector<Card>& A) {
    for (size_t i = 0; i < A.size(); ++i) {
        cout << A[i].suit << A[i].value;
        if (i < A.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

int main() {
    int N;
    cin >> N;
    vector<Card> card0(N), card1(N), card2(N);

    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1);
    printCards(card1);
    cout << (isStable(card0, card1) ? "Stable" : "Not stable") << endl;

    selectionSort(card2);
    printCards(card2);
    cout << (isStable(card0, card2) ? "Stable" : "Not stable") << endl;

    return 0;
}
