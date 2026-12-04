#include <iostream>
#include <print>
#include <string>
#include <vector>

void part1(const std::vector<std::string>& lines) {
    int maxR = lines.size();
    int maxC = lines[0].size();
    int result = 0;

    for (int r = 0; r < maxR; r++) {
        for (int c = 0; c < maxC; c++) {
            char p = lines[r][c];

            if (p == '#') {

                for (int i = 1; i < maxR - r && i < maxC - c; i++) {
                    if (lines[r + i][c] == '#' && lines[r][c + i] == '#' &&
                        lines[r + i][c + i] == '#') {
                        result++;
                    }
                }
            }
        }
    }
    std::println("Part 1: {}", result);
    return;
}

// brute force , find the next point on the right and use reflection to find the others
void part2(const std::vector<std::string>& lines) {
    int maxR = lines.size();
    int maxC = lines[0].size();
    int result = 0;

    for (int r = 0; r < maxR; r++) {
        for (int c = 0; c < maxC; c++) {
            char p = lines[r][c];

            if (p == '#') {

                for (int i = 1; r < maxR - i && i < maxC - c; i++) {
                    for (int z = 0; z <= c && r + i + z < maxR; z++) {

                        char right = lines[r + z][c + i];
                        char down = lines[r + i][c - z];
                        char diag = lines[r + z + i][c + i - z];
                        if (right == '#' && down == '#' && diag == '#') {
                            result++;
                        }
                    }
                }
            }
        }
    }
    std::println("Part 2: {}", result);
    return;
}
int main() {
    std::vector<std::string> lines;
    std::string s;

    while (getline(std::cin, s)) {
        lines.push_back(s);
    }

    part1(lines);
    part2(lines);
    return 0;
}
