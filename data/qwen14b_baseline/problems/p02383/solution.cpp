#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    vector<int> faces(6);
    for (int i = 0; i < 6; ++i) {
        cin >> faces[i];
    }

    string commands;
    cin >> commands;

    // Initial state: 1 is on top, 2 is on front, 3 is on right, 4 is on left, 5 is on bottom, 6 is on back
    int top = 0; // index of the top face
    int front = 1; // index of the front face

    for (char command : commands) {
        if (command == 'E') {
            // Rotate right
            swap(faces[top], faces[3]);
            swap(faces[3], faces[5]);
            swap(faces[5], faces[2]);
            swap(faces[2], faces[top]);
        } else if (command == 'W') {
            // Rotate left
            swap(faces[top], faces[2]);
            swap(faces[2], faces[5]);
            swap(faces[5], faces[3]);
            swap(faces[3], faces[top]);
        } else if (command == 'N') {
            // Rotate forward
            swap(faces[top], faces[1]);
            swap(faces[1], faces[5]);
            swap(faces[5], faces[4]);
            swap(faces[4], faces[top]);
        } else if (command == 'S') {
            // Rotate backward
            swap(faces[top], faces[4]);
            swap(faces[4], faces[5]);
            swap(faces[5], faces[1]);
            swap(faces[1], faces[top]);
        }
    }

    cout << faces[top] << endl;

    return 0;
}
