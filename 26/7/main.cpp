#include <cstdlib>
#include <iostream>
#include <map>
#include <print>
#include <ranges>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

std::regex at(R"((\w+) is at (-?\d+),(-?\d+))");
std::regex add(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
std::regex between(R"((\w+) is between (\w+) and (\w+))");

enum Op { AT, ADD, BET };

struct Input {
    Op op;
    std::string id;
    int x = 0;
    int y = 0;
    std::string b_a = "";
    std::string b_b = "";
    std::string from = "";
};

std::map<std::string, std::pair<int, int>> CORDS;

std::pair<int, int> process_inputs(std::map<std::string, std::vector<Input>>& m, std::string id) {
    if (CORDS.contains(id)) {
        return CORDS[id];
    }
    for (auto ope : m[id]) {

        switch (ope.op) {
        case Op::AT: {
            CORDS[ope.id] = {ope.x, ope.y};
            return CORDS[ope.id];
        }
        case Op::ADD: {
            const auto [x, y] = process_inputs(m, ope.from);
            CORDS[ope.id] = {x + ope.x, y + ope.y};
            return CORDS[ope.id];
        }
        case Op::BET: {

            const auto [ax, ay] = process_inputs(m, ope.b_a);
            const auto [bx, by] = process_inputs(m, ope.b_b);
            CORDS[ope.id] = {(ax + bx) / 2, (ay + by) / 2};
            return CORDS[ope.id];
        }
        default:
            std::println("bad op");
        }
    }
    return {0, 0};
}


// NOTE: dosent work
void process_inputs2(std::vector<Input> inputs) {
    std::erase_if(inputs, [&](const auto& input) {
        if (input.op == Op::AT) {
            CORDS[input.id] = {input.x, input.y};
            return true;
        }
        return false;
    });

    while (true) {
        auto removed = std::erase_if(inputs, [&](const auto& input) {
            if (input.op == Op::ADD) {
                if (CORDS.contains(input.from)) {
                    const auto [x, y] = CORDS[input.from];

                    CORDS[input.id] = {input.x + x, input.y + y};
                    return true;
                } else if (CORDS.contains(input.id)) {
                    const auto [x, y] = CORDS[input.id];

                    CORDS[input.from] = {x - input.x, y - input.y};
                    return true;
                }
            }
            if (input.op == Op::BET) {
                if (CORDS.contains(input.b_a) && CORDS.contains(input.b_b)) {
                    const auto [x1, y1] = CORDS[input.b_a];
                    const auto [x2, y2] = CORDS[input.b_b];

                    CORDS[input.id] = {(x1 + x2) / 2, (y1 + y2) / 2};
                    return true;

                } else if (CORDS.contains(input.id) && CORDS.contains(input.b_a)) {
                    const auto [x1, y1] = CORDS[input.id];
                    const auto [x2, y2] = CORDS[input.b_a];

                    CORDS[input.b_b] = {2 * x1 - x2, 2 * y1 - y2};
                    return true;

                } else if (CORDS.contains(input.id) && CORDS.contains(input.b_b)) {
                    const auto [x1, y1] = CORDS[input.id];
                    const auto [x2, y2] = CORDS[input.b_b];

                    CORDS[input.b_a] = {2 * x1 - x2, 2 * y1 - y2};
                    return true;
                }
            }
            return false;
        });

        if (removed == 0) {
            break;
        }
    }
}
Input parse_line(std::string line) {

    std::smatch m;

    if (std::regex_match(line, m, at)) {
        std::string id = m[1].str();
        int x = std::stoi(m[2]);
        int y = std::stoi(m[3]);
        return Input{Op::AT, id, x, y};

    } else if (std::regex_match(line, m, add)) {
        std::string id = m[1].str();
        int dx = std::stoi(m[2]);
        int dy = std::stoi(m[3]);
        std::string from = m[4].str();
        return Input{Op::ADD, id, dx, dy, "", "", from};

    } else if (std::regex_match(line, m, between)) {
        std::string id = m[1].str();
        std::string a = m[2].str();
        std::string b = m[3].str();
        return Input{Op::BET, id, 0, 0, a, b};
    }
    throw std::runtime_error("bad line");
}

void part1(const std::vector<std::string>& lines) {
    CORDS.clear();

    std::map<std::string, std::vector<Input>> m;
    for (auto line : lines) {
        auto input = parse_line(line);
        m[input.id].push_back(input);
    }
    auto result = process_inputs(m, "SHOVEL");

    std::println("Part 1: {} ", result);
}


// not done
void part2(const std::vector<std::string>& lines) {


    // std::vector<Input> inputs;
    // for (auto line : lines) {
    //     auto input = parse_line(line);
    //     inputs.push_back(input);
    // }
    // process_inputs2(inputs);
    //
    // auto result = CORDS["X"];

    std::println("Part 2: {} ", 1);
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
