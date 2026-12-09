#include <cmath>
#include <iostream>
#include <map>
#include <print>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

std::map<int, std::pair<int, int>> INIT_CORDS{
    {1, {47, 30}},
    {2, {29, 59}},
    {3, {56, 35}},

};

std::vector<int> find_nodes(std::unordered_map<int, std::set<int>> g, int src, int d) {
    std::queue<int> q;
    std::set<int> seen;
    std::vector<int> r;

    q.push(src);
    seen.insert(src);

    int dist = 0;
    while (!q.empty()) {
        int size = q.size();

        for (int i = 0; i < size; i++) {
            int t = q.front();
            q.pop();

            if (dist == d) {
                r.push_back(t);
            } else {
                for (int n : g[t]) {
                    if (seen.contains(n)) {
                        continue;
                    } else {
                        seen.insert(n);
                        q.push(n);
                    }
                }
            }
        }
        dist++;
    }
    return r;
}

void part1(const std::vector<std::string>& lines) {

    std::unordered_map<int, std::set<int>> g;
    for (const std::string& line : lines) {
        std::istringstream ss(line);

        int src;
        char sep;
        std::vector<int> dest;

        ss >> src >> sep;
        for (int n; ss >> n; ss >> sep) {
            dest.push_back(n);
            g[n].insert(src);
        }
        g[src].insert(dest.begin(), dest.end());
    }

    // std::println("graph: {}", g);
    int dist_middle = std::sqrt(g.size()) - 1;

    // find vertices
    std::vector<int> vertices;
    for (const auto& [k, v] : g) {
        if (v.size() == 2) {
            vertices.push_back(k);
        }
    }
    // std::println("vertices: {}", vertices);

    std::map<int, int> count;

    for (auto v : vertices) {
        auto results = find_nodes(g, v, dist_middle);
        // find intercection
        for (auto r : results) {
            count[r]++;
            if (count[r] == 4) {
                std::println("Part 1 : {}", r);
            }
        }
    }

    return;
}

int dist(std::unordered_map<int, std::set<int>>& g, int src, int dest) {

    std::queue<int> q;
    std::set<int> seen;

    q.push(src);
    seen.insert(src);

    int dist = 0;
    while (!q.empty()) {
        int size = q.size();

        for (int i = 0; i < size; i++) {
            int t = q.front();
            q.pop();

            if (t == dest) {
                return dist;
            } else {
                for (int n : g[t]) {
                    if (seen.contains(n)) {
                        continue;
                    } else {
                        seen.insert(n);
                        q.push(n);
                    }
                }
            }
        }
        dist++;
    }
    return dist;
}

std::set<std::pair<int, int>> get_around_cords(std::pair<int, int> src, int dist) {
    // |x2-x1|+|y2-y1|= d

    std::set<std::pair<int, int>> r;
    const auto [x1, y1] = src;

    for (int i = -dist; i <= dist; i++) {
        r.insert({x1 + i, y1 - (dist - std::abs(i))});
        r.insert({x1 + i, y1 + (dist - std::abs(i))});
    }
    return r;
}
std::set<std::pair<int, int>> find_cords(std::unordered_map<int, std::set<int>>& g,
                                         std::map<int, std::pair<int, int>> cords, int dest) {

    std::map<std::pair<int, int>, int> count;
    std::set<std::pair<int, int>> r;

    for (auto& [k, v] : cords) {
        int d = dist(g, k, dest);
        auto options = get_around_cords(v, d);

        for (auto o : options) {
            count[o]++;
            if (count[o] == cords.size()) {
                r.insert(o);
            }
        }
    }
    return r;
}
void part2(const std::vector<std::string>& lines) {

    int FINAL_DEST = 2026;
    std::unordered_map<int, std::set<int>> g;
    for (const std::string& line : lines) {
        std::istringstream ss(line);

        int src;
        char sep;
        std::vector<int> dest;

        ss >> src >> sep;
        for (int n; ss >> n; ss >> sep) {
            dest.push_back(n);
            g[n].insert(src);
        }
        g[src].insert(dest.begin(), dest.end());
    }

    // I accepted my fate, its easier to try all the possible cords...
    // The solution is r[1] ...
    //
    // std::vector<int> vertices;
    // std::map<int, std::set<std::pair<int, int>>> corners;
    // for (const auto& [k, v] : g) {
    //     if (v.size() == 2) {
    //         corners[k] = find_cords(g, INIT_CORDS, k);
    //     }
    // }

    auto r = find_cords(g, INIT_CORDS, FINAL_DEST);
    std::println("Part 2 : {}", r);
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
