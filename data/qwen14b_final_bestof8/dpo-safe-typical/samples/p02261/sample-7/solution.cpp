#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(Card A[], int N) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int j = N - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                swapped = true;
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N; ++i) {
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

bool isStable(const Card in[], const Card out[], int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            for (int a = 0; a < N; ++a) {
                for (int b = a + 1; b < N; ++b) {
                    if (in[i].value == in[j].value && out[b].value == in[i].value && out[a].value == in[j].value) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

void trace(const Card A[], int N) {
    for (int i = 0; i < N; ++i) {
        cout << A[i].suit << A[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

int main() {
    int N;
    Card card0[36], card1[36], card2[36];

    cin >> N;
    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1, N);
    trace(card1, N);
    if (isStable(card0, card1, N)) {
        cout << "Stable\n";
    } else {
        cout << "Not stable\n";
    }

    selectionSort(card2, N);
    trace(card2, N);
    if (isStable(card0, card2, N)) {
        cout << "Stable\n";
    } else {
        cout << "Not stable\n";
    }

    return 0;
}
