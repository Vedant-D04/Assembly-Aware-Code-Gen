#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(Card A[], int N) {
    bool flag = true;
    while (flag) {
        flag = false;
        for (int i = 1; i < N; ++i) {
            if (A[i].value < A[i - 1].value) {
                swap(A[i], A[i - 1]);
                flag = true;
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N - 1; ++i) {
        int minj = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swap(A[i], A[minj]);
        }
    }
}

void trace(Card A[], int N) {
    for (int i = 0; i < N; ++i) {
        cout << A[i].suit << A[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

bool isStable(Card in[], Card out[], int N) {
    for (int i = 0; i < N - 1; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (in[i].value == in[j].value) {
                bool found = false;
                for (int a = 0; a < N; ++a) {
                    for (int b = a + 1; b < N; ++b) {
                        if (out[a].value == in[j].value && out[b].value == in[i].value) {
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
    vector<Card> card0(N), card1(N), card2(N);

    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1.data(), N);
    trace(card1.data(), N);
    cout << (isStable(card0.data(), card1.data(), N) ? "Stable" : "Not stable") << '\n';

    selectionSort(card2.data(), N);
    trace(card2.data(), N);
    cout << (isStable(card0.data(), card2.data(), N) ? "Stable" : "Not stable") << '\n';

    return 0;
}
