#include <iostream>
#include <print>
#include <set>
#include <string>
#include <vector>

bool test_pattern(const std::string& line, int n) {

    for (int group = 0; group < n; group++) {
        // better with prev
        // char prev = '?';
        // need to be all the same
        // or
        // one char and the otheres ?
        // or
        // all ?
        // nah... , rip performance
        std::set<char> s;

        for (int i = group; i < line.size(); i += n) {
            char c = line[i];
            s.insert(c);
            if (s.size() > 2 || (s.size() >= 2 && !s.contains('?'))) {
                return false;
            }
            // std::println("{} - {}", group, c);
        }
    }
    return true;
}
void part1(const std::vector<std::string>& lines) {

    int result = 0;

    for (const auto& l : lines) {
        for (int i = 1; i <= l.size(); i++) {
            if (test_pattern(l, i)) {
                // std::println("{} {}", l, i);
                result += i;
                break;
            }
        }
    }
    std::println("Part 1: {}", result);
    return;
}

void part2(const std::string& line) {
    int result = 0;
    for (int i = 1; i <= line.size(); i++) {
        if (test_pattern(line, i)) {
            result = i;
            break;
        }
    }
    std::println("Part 2: {}", result);
    return;
}

int main() {
    std::vector<std::string> lines;
    std::string s;
    std::string all;

    while (getline(std::cin, s)) {
        lines.push_back(s);
        all.append(s);
    }

    part1(lines);
    part2(all);
    return 0;
}
