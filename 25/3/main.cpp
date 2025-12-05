#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
int getJol(std::string b) {
    int res = 0;
    for (int i = 0; i < b.size(); i++) {
        for (int j = i + 1; j < b.size(); j++) {
            auto nStr = b[i] + b[j];
            int n = (b[i] - '0') * 10 + (b[j] - '0');
            res = std::max(res, n);
        }
    }

    return res;
}
void part1(const std::vector<std::string>& lines) {
    int res = 0;
    for (const auto bank : lines) {
        int jol = getJol(bank);
        res += jol;
        std::cout << "Bank: " << bank << "| " << jol << "\n";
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
