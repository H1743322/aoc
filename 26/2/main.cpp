#include <iostream>
#include <map>
#include <print>
#include <string>
#include <vector>

const std::vector<char> wp = {'r', 'o', 'y', 'g', 'b', 'v'};

int distance (const std::string &line) {

    int size = wp.size();

    int result = 0;
    int prev = 1;

    for (const char c : line) {

        // find index
        auto it = std::find(wp.begin(), wp.end(), c);
        auto index = it - wp.begin() + 1;

        int walk = 0;
        if (index > prev) {
            walk = index - prev;
        }  else {
            walk = (size + index) - prev;
        }

        result += walk;
        prev = index;
        // std::println("{}", walk);
    }
    return result;

}

void part1(const std::vector<std::string>& lines) {

    std::string line = lines[0];

    int result = distance(line);
    std::cout << "Part 1: " << result << " \n";
}

void part2(const std::vector<std::string>& lines) {
    std::string best = "";

    std::string text = lines[0];
    std::map<char, int> count;

    for (const auto c : text) {
        count[c]++;
    }

    // find the first
    int start = 0;
    for (const auto w : wp) {
        if (count.contains(w)) {
            int n = count[w];
            best.append(n, w);
            count.erase(w);
            break;
        }
        start++;
    }

    // populate inverse
    for (int i = wp.size() - 1; i > start; i--) {
        char w = wp[i];
        if (count.contains(w)) {
            int n = count[w];
            best.append(n, w);
        }
    }
    int result = distance(best);


    std::println("Part 2: {}, {}", best , result);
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
