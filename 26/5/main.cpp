#include <cstdlib>
#include <iostream>
#include <print>
#include <ranges>
#include <set>
#include <string>
#include <vector>

enum Op { MULT, ADD, SUB, REP, OCT, BKSP, APP, DIV };

struct Input {
    Op op;
    int value = 0;
    int replaced = 0;
};

int process_op(Input i, int r) {
    switch (i.op) {
    case Op::MULT:
        return r * i.value;
    case Op::DIV:
        return r / i.value;
    case Op::APP:
        // only for single digit value
        return r * 10 + i.value;

    case Op::REP: {
        auto s = std::to_string(r);
        std::replace(s.begin(), s.end(), '0' + i.replaced, '0' + i.value);
        return std::stoi(s);
    }
    case Op::OCT:
        return std::stoi(std::format("{:o}", r));

    case Op::BKSP: {
        return r / 10;
    }

    default:
        std::println("rip");
        return 0;
    }
}
std::vector<Input> parse_line(const std::string line) {

    std::vector<Input> inputs;
    for (auto part : line | std::views::split(' ')) {
        std::string_view raw(part);
        // std::println("{}", raw);

        // i know the value parce is bad
        if (std::isdigit(raw[1]) && raw[2] == ']') {
            int value = raw[1] - '0';
            inputs.push_back(Input{Op::APP, value});
        } else if (raw[1] == '*') {
            int value = raw[2] - '0';
            inputs.push_back(Input{Op::MULT, value});
        } else if (raw[1] == '/') {
            int value = raw[2] - '0';
            inputs.push_back(Input{Op::DIV, value});
        } else if (raw[2] == '-') {
            int replaced = raw[1] - '0';
            int value = raw[4] - '0';
            inputs.push_back(Input{Op::REP, value, replaced});
        } else if (raw[1] == 'o') {
            inputs.push_back(Input{Op::OCT});
        } else if (raw[1] == 'b') {
            inputs.push_back(Input{Op::BKSP});
        } else {
            std::println("WELL WELL");
        }
    }
    return inputs;
}

// PTSD: backtracking
void solve(const std::vector<Input>& inputs, int r, int d, std::set<int>& uniq) {
    if (d == 3) {
        // std::println("result {}", r);
        uniq.insert(r);
        return;
    }
    for (auto in : inputs) {
        int res = process_op(in, r);
        solve(inputs, res, d + 1, uniq);
    }
}
void solve2(const std::vector<Input>& inputs, int r, std::set<int>& uniq) {
    if (uniq.contains(r)) {
        return;
    }
    uniq.insert(r);
    for (auto in : inputs) {
        int res = process_op(in, r);
        if (res > 9999) {
            continue;
        }
        solve2(inputs, res, uniq);
    }
}

void part1(const std::vector<std::string>& lines) {
    std::string line = lines[0];
    auto inputs = parse_line(line);

    std::set<int> uniq;
    solve(inputs, 0, 0, uniq);

    int sum = 0;
    for (const auto n : uniq) {
        sum += n;
    }

    std::println("Part 1: {} ", sum);
}

void part2(const std::vector<std::string>& lines) {

    std::string line = lines[0];
    auto inputs = parse_line(line);

    std::set<int> uniq;
    solve2(inputs, 0, uniq);

    int sum = 0;
    for (const auto n : uniq) {
        sum += n;
    }

    std::println("Part 2: {} ", sum);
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
