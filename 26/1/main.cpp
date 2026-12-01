#include <iostream>
#include <map>
#include <string>
#include <vector>

void part1(const std::vector<std::string>& lines) {
    std::string text;
    std::map<int, int> count;
    std::multimap<int, int> count_inv;
    for (const auto text : lines) {
        auto n = std::stoi(text);
        count[n]++;
    }

    for (const auto [i, v] : count) {
        count_inv.insert({v,i});
    }
    int n = 0;
    int result = 1;
    for (auto it = count_inv.rbegin(); it != count_inv.rend() && n < 3; ++it, ++n) {
        result*=it->second;
        // std::cout << it->first << " " << it->second << '\n';
    }


    std::cout << "Part 1: "<< result<<" \n";

}

void part2(const std::vector<std::string>& lines) {
    std::string text;
    std::map<int, int> count;
    std::multimap<int, int> count_inv;
    for (const auto text : lines) {
        auto n = std::stoi(text);
        count[n]++;
    }

    for (const auto [i, v] : count) {
        count_inv.insert({v,i});
    }
    int n = 0;
    int result = 1;
    for (auto it = count_inv.begin(); it != count_inv.end() && n < 3; ++it, ++n) {
        result*=it->second;
        // std::cout << it->first << " " << it->second << '\n';
    }


    std::cout << "Part 2: "<< result<<" \n";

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
