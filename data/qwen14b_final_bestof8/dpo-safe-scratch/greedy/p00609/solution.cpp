#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    ll x, y;
};

bool compareX(const Point &p1, const Point &p2) {
    return p1.x < p2.x;
}

bool compareY(const Point &p1, const Point &p2) {
    return p1.y < p2.y;
}

ll distSquare(Point p1, Point p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

ll countInRange(vector<Point> &points, Point center, ll R) {
    ll count = 0;
    for (auto &point : points) {
        if (distSquare(point, center) <= 4 * R * R) {
            count++;
        }
    }
    return count;
}

void mergeX(vector<Point> &arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<Point> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].x <= R[j].x) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortX(vector<Point> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSortX(arr, l, m);
        mergeSortX(arr, m + 1, r);

        mergeX(arr, l, m, r);
    }
}

void mergeY(vector<Point> &arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<Point> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].y <= R[j].y) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortY(vector<Point> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSortY(arr, l, m);
        mergeSortY(arr, m + 1, r);

        mergeY(arr, l, m, r);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN), bullets(BN);

        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }

        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }

        mergeSortX(bullets, 0, BN - 1);

        ll totalPower = 0;

        for (auto &plane : planes) {
            totalPower += countInRange(bullets, plane, R);
        }

        cout << totalPower << "\n";
    }

    return 0;
}
