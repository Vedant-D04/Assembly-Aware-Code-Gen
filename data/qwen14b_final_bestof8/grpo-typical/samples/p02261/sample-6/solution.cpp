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
        for (size_t j = A.size() - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                flag = true;
            }
        }
    }
}

void selectionSort(vector<Card>& A) {
    for (size_t i = 0; i < A.size(); ++i) {
        size_t minj = i;
        for (size_t j = i + 1; j < A.size(); ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swap(A[i], A[minj]);
        }
    }
}

void trace(const vector<Card>& A) {
    for (size_t i = 0; i < A.size(); ++i) {
        cout << A[i].suit << A[i].value;
        if (i < A.size() - 1) cout << " ";
    }
    cout << endl;
}

bool isStable(const vector<Card>& in, const vector<Card>& out) {
    for (size_t i = 0; i < in.size(); ++i) {
        for (size_t j = i + 1; j < in.size(); ++j) {
            if (in[i].value == in[j].value) {
                bool found = false;
                for (size_t a = 0; a < out.size(); ++a) {
                    if (out[a].value == in[i].value && out[a].suit == in[i].suit) {
                        if (!found) {
                            found = true;
                        } else {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<Card> card1(N);
    vector<Card> card2(N);
    vector<Card> card0(N);

    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1);
    trace(card1);
    if (isStable(card0, card1)) {
        cout << "Stable" << endl;
    } else {
        cout << "Not stable" << endl;
    }

    selectionSort(card2);
    trace(card2);
    if (isStable(card0, card2)) {
        cout << "Stable" << endl;
    } else {
        cout << "Not stable" << endl;
    }

    return 0;
}
