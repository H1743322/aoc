#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

void part1(std::vector<std::string>& lines) {
    int res = 0;
    for (int y = 1; y < lines.size(); y++) {
        for (int x = 0; x < lines.size(); x++) {
            char prev = lines[y - 1][x];
            char& curr = lines[y][x];
            char& l = lines[y][x - 1];
            char& r = lines[y][x + 1];
            if (prev == 'S') {
                curr = '|';
            }
            if (prev == '|' && curr != '^') {
                curr = '|';
            }
            if (curr == '^') {
                l = '|';
                r = '|';
            }

            if (curr == '^' && prev == '|') {
                res++;
            }
        }
    }

    std::cout << "Part 1: " << res << "\n";
}

int main() {
    std::vector<std::string> lines;
    std::string s;

    while (getline(std::cin, s)) {
        lines.push_back(s);
    }

    part1(lines);
    return 0;
}
