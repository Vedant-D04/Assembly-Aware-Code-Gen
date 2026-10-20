#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void maxHeapify(vector<int>& A, int i, int H) {
    int l = 2 * i + 1; // left child
    int r = 2 * i + 2; // right child
    int largest = i;

    if (l < H && A[l] > A[largest]) {
        largest = l;
    }
    if (r < H && A[r] > A[largest]) {
        largest = r;
    }
    if (largest != i) {
        swap(A[i], A[largest]);
        maxHeapify(A, largest, H);
    }
}

void buildMaxHeap(vector<int>& A, int H) {
    for (int i = H / 2 - 1; i >= 0; --i) {
        maxHeapify(A, i, H);
    }
}

int main() {
    int H;
    cin >> H;
    vector<int> A(H);
    for (int i = 0; i < H; ++i) {
        cin >> A[i];
    }

    buildMaxHeap(A, H);

    for (int i = 0; i < H; ++i) {
        cout << " " << A[i];
    }
    cout << endl;

    return 0;
}
