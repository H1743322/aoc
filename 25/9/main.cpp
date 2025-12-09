
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

void part1(std::vector<std::string>& lines) {
    long res = 0;
    std::vector<std::pair<int, int>> cords;
    for (auto l : lines) {
        int pos = l.find(",");
        auto first = l.substr(0, pos);
        auto second = l.substr(pos + 1);

        auto n1 = std::stol(first);
        auto n2 = std::stol(second);
        cords.push_back({n1, n2});
    }
    for (auto [x1, y1] : cords) {
        for (auto [x2, y2] : cords) {
            if (x1 != x2 && y1 != y2) {

                long h = y2 - y1 + 1;
                long w = x2 - x1 + 1;
                long area = std::abs(h * w);
                res = std::max(res, area);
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
