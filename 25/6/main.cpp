#include <cstdio>
#include <iostream>
#include <regex>
#include <set>
#include <string>
#include <utility>
#include <vector>

static constexpr char ops[] = {'+', '*', '-'};

void part1(const std::vector<std::vector<int>>& lines, const std::string& op) {
    unsigned long long res = 0;
    std::vector<std::vector<int>> numbers;

    auto ops = op;
    ops.erase(std::remove_if(ops.begin(), ops.end(), [](char c) { return c == ' '; }), ops.end());

    for (int i = 0; i < ops.size(); i++) {
        unsigned long long v = lines[0][i];
        for (auto j = 1; j < lines.size(); j++) {
            auto l = lines[j];

            auto n = l[i];
            switch (ops[i]) {
            case '+':
                v += n;
                break;
            case '-':
                v -= n;
                break;
            case '*':
                v *= n;
                break;
            }
        }
        res += v;
    }

    std::cout << "Part 1: " << res << "\n";
}
int main() {
    std::vector<std::vector<int>> lines;
    std::string op;
    std::string s;

    while (getline(std::cin, s)) {
        bool isOp = (std::string("+-*").find(s[0]) != std::string::npos);
        if (!s.empty() && isOp) {
            op = s;
            break;
        } else {
            std::istringstream iss(s);
            std::vector<int> row;
            int value;
            while (iss >> value) {
                row.push_back(value);
            }
            lines.push_back(std::move(row));
        }
    }

    part1(lines, op);
    return 0;
}
