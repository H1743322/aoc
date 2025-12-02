#include <iostream>
#include <string>
#include <vector>

void part1(const std::vector<std::string>& lines) {
    std::string text;
    int dial = 50;
    int result = 0;
    for (const auto text : lines) {
        auto nStr = text.substr(1);
        auto n = std::stoi(nStr);

        if (text.front() == 'R') {
            dial += n;
        } else {
            dial -= n;
        }
        dial = ((dial % 100) + 100) % 100;
        if (dial == 0) {
            result++;
        }
    }

    std::cout << "Part 1: " << result << "\n";
}
int mod(int n, int m) {
    int res = 0;
    while (n > 0 || n < m) {
        n = n / m;
    }
    return res;
}

void part2(const std::vector<std::string>& lines) {
    std::string text;
    int dial = 50;
    int result = 0;

    for (const auto text : lines) {
        auto nStr = text.substr(1);
        auto n = std::stoi(nStr);
        int dir = 1;

        if (text.front() == 'L') {
            dir = -1;
        }
        for (int i = 0; i < n; i++) {
            dial = (dial + (1 * dir)) % 100;
            if (dial == 0) {
                result++;
            }
        }
    }

    std::cout << "Part 2 : " << result << "\n";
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
