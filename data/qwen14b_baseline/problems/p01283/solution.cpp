#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

double calculateEntropy(const vector<int>& counts, int N) {
    double entropy = 0.0;
    for (int count : counts) {
        if (count > 0) {
            double p = static_cast<double>(count) / N;
            entropy -= p * log2(p);
        }
    }
    return entropy;
}

vector<int> generateRandomSeries(int S, int A, int C, int M, int N) {
    vector<int> series(N);
    series[0] = S;
    for (int i = 1; i < N; ++i) {
        series[i] = (A * series[i - 1] + C) % M;
    }
    return series;
}

vector<int> countOccurrences(const vector<int>& series, const vector<int>& input) {
    vector<int> counts(256, 0);
    for (size_t i = 0; i < series.size(); ++i) {
        counts[(input[i] + series[i]) % 256]++;
    }
    return counts;
}

vector<int> findBestParameters(const vector<int>& input) {
    int bestS = 0, bestA = 0, bestC = 0;
    double minEntropy = numeric_limits<double>::max();

    for (int S = 0; S <= 15; ++S) {
        for (int A = 0; A <= 15; ++A) {
            for (int C = 0; C <= 15; ++C) {
                vector<int> series = generateRandomSeries(S, A, C, 256, input.size());
                vector<int> counts = countOccurrences(series, input);
                double entropy = calculateEntropy(counts, input.size());

                if (entropy < minEntropy || (entropy == minEntropy && (S < bestS || (S == bestS && A < bestA) || (S == bestS && A == bestA && C < bestC)))) {
                    minEntropy = entropy;
                    bestS = S;
                    bestA = A;
                    bestC = C;
                }
            }
        }
    }

    return {bestS, bestA, bestC};
}

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> input(N);
        for (int i = 0; i < N; ++i) {
            cin >> input[i];
        }
        vector<int> result = findBestParameters(input);
        cout << result[0] << " " << result[1] << " " << result[2] << endl;
    }
    return 0;
}
