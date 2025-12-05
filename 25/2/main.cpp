
#include <iostream>
#include <string>
#include <vector>
std::vector<std::string> parseLine(std::string line) {
    std::vector<std::string> res;
    int i = 0;
    while (i < line.size()) {
        i = line.find(",");
        res.push_back(line.substr(0, i));
        line.erase(0, i + 1);
    }

    return res;
}
bool checkValidId(long long& number) {
    auto n = std::to_string(number);
    int l = n.size();
    if (l % 2 != 0) {
        return false;
    }
    int m = l / 2;
    auto f = n.substr(0, m);
    auto s = n.substr(m);
    if (f == s) {
        return true;
    }
    return false;
}
bool checkValidId2(long long number) {
    std::string n = std::to_string(number);
    int l = n.size();
    std::string n2 = n + n;
    std::string t = n2.substr(1, 2 * l - 2);

    return t.find(n) != std::string::npos;
}

void part1(std::vector<std::string> lines) {
    long long res = 0;
    for (auto l : lines) {
        int pos = l.find("-");
        auto first = l.substr(0, pos);
        auto second = l.substr(pos + 1);

        auto n1 = std::stoll(first);
        auto n2 = std::stoll(second);

        for (auto i = n1; i <= n2; i++) {
            if (checkValidId(i)) {
                res += i;
            }
        }
    }
    std::cout << "Part 1: " << res << "\n";
}
void part2(std::vector<std::string> lines) {
    long long res = 0;
    for (auto l : lines) {
        int pos = l.find("-");
        auto first = l.substr(0, pos);
        auto second = l.substr(pos + 1);

        auto n1 = std::stoll(first);
        auto n2 = std::stoll(second);
        for (auto i = n1; i <= n2; i++) {
            if (checkValidId2(i)) {
                res += i;
            }
        }
    }
    std::cout << "Part 2: " << res << "\n";
}
int main() {
    std::string s;

    getline(std::cin, s);
    auto lines = parseLine(s);
    part1(lines);
    part2(lines);
    return 0;
}
