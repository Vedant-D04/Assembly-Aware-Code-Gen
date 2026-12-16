#include <iostream>
#include <string>
#include <cctype>
#include <vector>

using namespace std;

long long parseNumber(const string &s, int &pos) {
    long long num = 0;
    while (pos < s.size() && isdigit(s[pos])) {
        num = num * 10 + (s[pos] - '0');
        ++pos;
    }
    return num;
}

void decompress(const string &s, long long targetIndex, int pos, int depth, long long currentLength, char *buffer, int &bufferPos) {
    if (targetIndex >= currentLength) {
        return;
    }

    while (pos < s.size()) {
        if (isdigit(s[pos])) {
            long long repeatCount = parseNumber(s, pos);
            if (s[pos] == '(') {
                ++pos; // skip '('
                int startDepth = depth;
                decompress(s, targetIndex, pos, depth + 1, currentLength, buffer, bufferPos);
                int innerLength = bufferPos - startDepth * 1000; // Assuming max depth is 1000
                --depth;
                if (currentLength + repeatCount * innerLength > targetIndex) {
                    repeatCount = (targetIndex - currentLength + innerLength - 1) / innerLength;
                }
                currentLength += repeatCount * innerLength;
                for (int j = 0; j < repeatCount; ++j) {
                    for (int k = 0; k < innerLength; ++k) {
                        buffer[bufferPos++] = buffer[startDepth * 1000 + k];
                    }
                }
                if (currentLength > targetIndex) {
                    return;
                }
                ++pos; // skip ')'
            } else {
                if (s[pos] == 'C') {
                    if (currentLength + repeatCount > targetIndex) {
                        repeatCount = targetIndex - currentLength + 1;
                    }
                    for (int j = 0; j < repeatCount; ++j) {
                        buffer[bufferPos++] = 'C';
                    }
                    currentLength += repeatCount;
                    if (currentLength > targetIndex) {
                        return;
                    }
                }
                ++pos; // skip non-'(' character
            }
        } else {
            if (s[pos] == '(') {
                ++pos; // skip '('
                decompress(s, targetIndex, pos, depth + 1, currentLength, buffer, bufferPos);
                --depth;
                ++pos; // skip ')'
            } else if (s[pos] == ')') {
                return;
            } else {
                if (currentLength >= targetIndex) {
                    return;
                }
                buffer[bufferPos++] = s[pos];
                ++currentLength;
                if (currentLength > targetIndex) {
                    return;
                }
                ++pos;
            }
        }
    }
}

char getIthCharacter(const string &s, long long i) {
    if (s.empty() || i < 0) {
        return '0';
    }

    static const int bufferSize = 1000000; // Assuming the maximum possible length of decompressed string
    char buffer[bufferSize];
    int bufferPos = 0;

    decompress(s, i, 0, 0, 0, buffer, bufferPos);

    if (i >= bufferPos) {
        return '0';
    }
    return buffer[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long i;
    while (cin >> s >> i && !(s == "0" && i == 0)) {
        cout << getIthCharacter(s, i) << '\n';
    }

    return 0;
}
