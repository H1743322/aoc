#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

void part1(const std::vector<std::string>& range, const std::vector<std::string>& numbers) {
    int res = 0;
    std::vector<std::pair<long, long>> p;
    for (const auto s : range) {
        int pos = s.find("-");
        auto n1S = s.substr(0, pos);
        auto n2S = s.substr(pos + 1);
        long n1 = std::stol(n1S);
        long n2 = std::stol(n2S);
        p.push_back({n1, n2});
    }
    for (const auto nStr : numbers) {

        auto n = std::stol(nStr);
        for (const auto [a, b] : p) {
            if (n >= a && n <= b) {
                res++;
                break;
            }
        }
    }

    std::cout << "Part 1: " << res << "\n";
}

// wall of shame
void part2Shame(const std::vector<std::string>& range) {
    int res = 0;
    std::vector<std::pair<long, long>> p;
    std::set<long> se;

    for (const auto s : range) {
        int pos = s.find("-");
        auto n1S = s.substr(0, pos);
        auto n2S = s.substr(pos + 1);
        long n1 = std::stol(n1S);
        long n2 = std::stol(n2S);
        p.push_back({n1, n2});

        std::printf("%ld %ld \n", n1, n2);
        for (auto i = n1; i <= n2; i++) {
            se.insert(i);
        }
    }
    res = se.size();

    std::cout << "Part 2: " << res << "\n";
}

// Bad
void part2(const std::vector<std::string>& range) {
    unsigned long long res = 0;

    std::vector<std::pair<unsigned long, unsigned long>> p;
    for (const auto s : range) {
        int pos = s.find("-");
        auto n1S = s.substr(0, pos);
        auto n2S = s.substr(pos + 1);
        auto a = std::stoul(n1S);
        auto b = std::stoul(n2S);
        // std::printf("(a,b): %ld %ld \n", a, b);

        for (auto& [c, d] : p) {
            // std::printf("[>] (%ld,%ld) (%ld,%ld) \n", a, b, c, d);
            if (c >= a && c <= b && d >= b) {
                // std::printf("[a] (c,d): %ld %ld\n", c, d);
                a = a;
                b = d;
                c = 0;
                d = 0;
                continue;
            }
            if (c <= a && d >= a && d <= b) {
                // std::printf("[b] (c,d): %ld %ld\n", c, d);
                a = c;
                b = b;
                c = 0;
                d = 0;
                continue;
            }
            if (a <= c && b >= d) {
                // std::printf("[c] (c,d): %ld %ld\n", c, d);
                c = 0;
                d = 0;
                continue;
            }
            if (c <= a && d >= b) {
                // std::printf("[d] (c,d): %ld %ld\n", c, d);
                a = 0;
                b = 0;
                continue;
            }
        }
        // std::printf("> insert: %ld %ld \n", a, b);
        p.push_back({a, b});

    }
    for (const auto [a, b] : p) {
        std::printf("%lu %lu \n", a, b);
        if (a != 0 && b != 0) {
            res += b - a + 1;
        }
    }

    std::cout << "Part 2: " << res << "\n";
}

int main() {
    std::vector<std::string> range;
    std::vector<std::string> lines;
    std::string s;

    while (getline(std::cin, s)) {
        if (s.find("-") != std::string::npos) {
            range.push_back(s);
            continue;
        }
        if (s == "") {
            continue;
        }
        lines.push_back(s);
    }

    part1(range, lines);
    part2(range);
    return 0;
}
