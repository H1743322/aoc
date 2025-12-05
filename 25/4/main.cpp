#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include <queue>

const std::vector<std::pair<int, int>> dir = {{1, 0},  {1, 1},  {0, 1},  {-1, -1},
                                              {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
void part1(std::vector<std::string>& lines) {
    int res = 0;
    int lx = lines[0].size();
    int ly = lines.size();
    for (int y = 0; y < lines.size(); y++) {
        for (int x = 0; x < lines[y].size(); x++) {
            auto c = lines[x][y];
            int count = 0;
            if (c == '@') {

                for (const auto t : dir) {
                    int nx = x + t.first;
                    int ny = y + t.second;
                    if (nx < lx && nx >= 0 && ny < ly && ny >= 0) {
                        auto r = lines[nx][ny];
                        if (r == '@') {
                            count++;
                        }
                    }
                }
                if (count < 4) {
                    res++;
                }
            }
        }
    }

    std::cout << "Part 1: " << res << "\n";
}

// have a queue
void part2(std::vector<std::string>& lines) {
    int res = 0;
    int lx = lines[0].size();
    int ly = lines.size();
    bool f = true;
    while (f) {

        f = false;
        for (int y = 0; y < lines.size(); y++) {
            for (int x = 0; x < lines[y].size(); x++) {
                auto c = lines[x][y];
                int count = 0;
                if (c == '@') {

                    for (const auto t : dir) {
                        int nx = x + t.first;
                        int ny = y + t.second;
                        if (nx < lx && nx >= 0 && ny < ly && ny >= 0) {
                            auto r = lines[nx][ny];
                            if (r == '@') {
                                count++;
                            }
                        }
                    }
                    if (count < 4) {
                        res++;
                        lines[x][y] = '.';
                        f = true;
                    }
                }
            }
        }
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
