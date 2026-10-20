#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    vector<int> faces(6);
    for (int i = 0; i < 6; ++i) {
        cin >> faces[i];
    }

    unordered_map<int, int> faceMap;
    for (int i = 0; i < 6; ++i) {
        faceMap[faces[i]] = i;
    }

    int q;
    cin >> q;

    while (q--) {
        int top, front;
        cin >> top >> front;

        // Find the index of top and front faces
        int topIndex = faceMap[top];
        int frontIndex = faceMap[front];

        // Calculate the index of the right face
        int rightIndex = (topIndex + frontIndex) % 3;
        if (rightIndex == 0) {
            rightIndex = 3;
        } else if (rightIndex == 1) {
            rightIndex = 4;
        } else if (rightIndex == 2) {
            rightIndex = 5;
        }

        cout << faces[rightIndex] << endl;
    }

    return 0;
}
