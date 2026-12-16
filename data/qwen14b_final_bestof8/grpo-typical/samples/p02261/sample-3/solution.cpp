#include <iostream>
#include <algorithm>
#include <stdio.h>
using namespace std;

void bubbleSort(Card A[], int N);
void selectionSort(Card A[], int N);
void trace(const Card A[], int N);
bool isStable(const Card in[], const Card out[], int N);
bool DataEqual(const Card* in, const Card* out);

struct Card {
    char suit, value;
};

int main() {
    int N;
    Card card0[36];
    Card card1[36];
    Card card2[36];

    cin >> N;

    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1, N);
    trace(card1, N);
    if (isStable(card0, card1, N)) {
        cout << "Stable" << '\n';
    } else {
        cout << "Not stable" << '\n';
    }

    selectionSort(card2, N);
    trace(card2, N);
    if (isStable(card0, card2, N)) {
        cout << "Stable" << '\n';
    } else {
        cout << "Not stable" << '\n';
    }

    return 0;
}

void bubbleSort(Card A[], int N) {
    bool flag = true;
    while (flag) {
        flag = false;
        for (int j = N - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                flag = true;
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

void trace(const Card A[], int N) {
    cout << A[0].suit << A[0].value;
    for (int i = 1; i < N; ++i) {
        cout << " " << A[i].suit << A[i].value;
    }
    cout << endl;
}

bool isStable(const Card in[], const Card out[], int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (in[i].value == in[j].value) {
                bool found_i = false, found_j = false;
                for (int k = 0; k < N; ++k) {
                    if (!found_i && DataEqual(&in[i], &out[k])) {
                        found_i = true;
                    }
                    if (!found_j && DataEqual(&in[j], &out[k])) {
                        found_j = true;
                    }
                    if (found_i && found_j) {
                        break;
                    }
                }
                if (!found_i || !found_j) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool DataEqual(const Card* in, const Card* out) {
    return in->value == out->value && in->suit == out->suit;
}
