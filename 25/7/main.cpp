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

void part2(std::vector<std::string>& lines) {
    unsigned long long res = 0;
    std::vector<std::vector<unsigned long long>> v;
    v.assign(lines.size(), std::vector<unsigned long long>(lines[0].size(), 0));

    for (int y = 1; y < lines.size(); y++) {
        for (int x = 0; x < lines.size(); x++) {
            char prev = lines[y - 1][x];
            char& curr = lines[y][x];
            char& l = lines[y][x - 1];
            char& r = lines[y][x + 1];

            auto& v_c = v[y][x];
            auto& v_p = v[y - 1][x];
            auto& v_l = v[y][x - 1];
            auto& v_r = v[y][x + 1];

            if (prev == 'S') {
                curr = '|';
                v_c = 1;
            }
            if (prev == '|' && curr != '^') {
                curr = '|';
                v_c = v_p + v_c;
            }
            if (curr == '^') {
                l = '|';
                r = '|';
                v_l = v_l + v_p;
                v_r = v_r + v_p;
            }
        }
    }
    // for (auto l : lines) {
    //     std::printf("%s\n", l.c_str());
    // }
    // for (auto ns : v) {
    //     for (auto n : ns) {
    //         std::printf("%llu ", n);
    //     }
    //     std::printf("\n");
    // }
    for (auto ns : v[v.size() - 1]) {
        res += ns;
    }

    std::cout << "Part 2: " << res << "\n";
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
