#include <flat_map>
#include <format>
#include <ios>
#include <iostream>
#include <print>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <variant>
#include <vector>

using std::flat_map;
using std::pair;
using std::string;

int solve(bool part_two);

int main() {
    std::println("Part one: {}", solve(false));
    std::println("Part two: {}", solve(true));
}

struct operation {
    enum class type_enum {
        Append,
        Multiply,
        Divide,
        Replace,
        Octal,
        Bksp,
    };

    type_enum type;
    std::optional<std::variant<int, pair<int, int>>> args = std::nullopt;
};

const std::vector<operation> operations {
    {operation::type_enum::Append, 9},
    {operation::type_enum::Multiply, 9},
    {operation::type_enum::Divide, 2},
    {operation::type_enum::Replace, pair(1, 9)},
    {operation::type_enum::Octal},
    {operation::type_enum::Bksp}
};

struct state {
    int value = 0;
    int num_presses = 0;
};

int solve(bool part_two) {
    flat_map<int, int> seen_values;
    seen_values.emplace(0, 0);
    std::queue<state> Q;
    Q.emplace(state{});
    int ans = 0;
    while (!Q.empty()) {
        state const s = Q.front();
        Q.pop();

        for (operation const& o : operations) {
            int next_value = s.value;
            switch (o.type) {
            case operation::type_enum::Append:
                if (next_value == 0) next_value = std::get<int>(o.args.value());
                else next_value = 10*next_value + std::get<int>(o.args.value());
                break;
            case operation::type_enum::Multiply:
                next_value *= std::get<int>(o.args.value());
                break;
            case operation::type_enum::Divide:
                next_value /= std::get<int>(o.args.value());
                break;
            case operation::type_enum::Replace: {
                string next_value_str = std::to_string(next_value);
                char const from = char('0' + std::get<pair<int, int>>(o.args.value()).first);
                char const to   = char('0' + std::get<pair<int, int>>(o.args.value()).second);
                for (char& c : next_value_str) if (c == from) c = to;
                next_value = std::stoi(next_value_str);
                break;
            } case operation::type_enum::Octal: {
                std::stringstream ss;
                ss << std::oct << next_value;
                next_value = std::stoi(ss.str());
                break;
            } case operation::type_enum::Bksp:
                if (next_value < 10) next_value = 0;
                else next_value /= 10;
                break;
            }

            if (!part_two && s.num_presses > 2) continue;
            
            if (part_two && next_value > 9999) continue;

            if (!seen_values.contains(next_value)) {
                seen_values.emplace(next_value, s.num_presses + 1);
                Q.emplace(next_value, s.num_presses + 1);
            }
        }
    }

    for (auto const& [value, _] : seen_values) ans += value;
    return ans;
}
