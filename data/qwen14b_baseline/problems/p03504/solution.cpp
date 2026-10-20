#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Program {
    int start;
    int end;
    int channel;
};

bool comparePrograms(const Program& a, const Program& b) {
    return a.end < b.end;
}

int minRecorders(int N, int C, vector<Program>& programs) {
    sort(programs.begin(), programs.end(), comparePrograms);

    vector<int> recorders(C + 1, 0);
    int maxRecorders = 0;

    for (const auto& program : programs) {
        int channel = program.channel;
        int earliestFreeTime = recorders[channel];

        if (earliestFreeTime > program.start) {
            // We need a new recorder for this channel
            maxRecorders++;
        } else {
            // Reuse an existing recorder
            recorders[channel] = program.end;
        }
    }

    return maxRecorders;
}

int main() {
    int N, C;
    cin >> N >> C;

    vector<Program> programs(N);
    for (int i = 0; i < N; ++i) {
        cin >> programs[i].start >> programs[i].end >> programs[i].channel;
    }

    int result = minRecorders(N, C, programs);
    cout << result << endl;

    return 0;
}
