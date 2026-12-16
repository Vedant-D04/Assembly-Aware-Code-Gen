#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;

void bubbleSort(Card A[], int N); // Bubble Sort function
void selectionSort(Card A[], int N); // Selection Sort function
void trace(Card A[], int N); // Function to print the array
bool isStable(Card in[], Card out[], int N); // Function to check stability

struct Card {
    char suit, value;
};

int main() {
    int N;
    Card card0[36];
    Card card1[36];
    Card card2[36];

    cin >> N;

    for (int i = 0; i < N; i++) {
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
    bool swapped;
    do {
        swapped = false;
        for (int j = 1; j < N; j++) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                swapped = true;
            }
        }
    } while (swapped);
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < N; j++) {
            if (A[j].value < A[minIndex].value) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(A[i], A[minIndex]);
        }
    }
}

void trace(Card A[], int N) {
    cout << A[0].suit << A[0].value;
    for (int i = 1; i < N; i++) {
        cout << " " << A[i].suit << A[i].value;
    }
    cout << endl;
}

bool isStable(Card in[], Card out[], int N) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (in[i].value == in[j].value) {
                bool foundI = false;
                bool foundJ = false;
                for (int k = 0; k < N; k++) {
                    if (!foundI && out[k].value == in[i].value && out[k].suit == in[i].suit) {
                        foundI = true;
                    }
                    if (!foundJ && out[k].value == in[j].value && out[k].suit == in[j].suit) {
                        foundJ = true;
                    }
                    if (foundI && foundJ) {
                        break;
                    }
                }
                if (!foundI || !foundJ) {
                    return false;
                }
            }
        }
    }
    return true;
}
