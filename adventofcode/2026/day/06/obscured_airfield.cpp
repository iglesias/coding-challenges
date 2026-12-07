#include <format>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using std::unordered_map;
using std::unordered_set;
using std::vector;

auto split(std::string_view str, std::string_view sep=" ") -> std::vector<std::string> {
    return str
        | std::views::split(sep)
        | std::views::transform([](auto&& part) {
              return std::string(part.begin(), part.end());
          })
        | std::ranges::to<std::vector>();
}

unordered_map<int, vector<int>> read_input();
int solve(unordered_map<int, vector<int>> const&);

int main() {
    auto const A = read_input();
    std::println("Part one: {}", solve(A));
}

unordered_map<int, vector<int>> read_input() {
    unordered_map<int, vector<int>> A;
    std::string line;
    while (std::getline(std::cin, line)) {
        auto const first_split = split(line, "-");
        auto const second_split = split(first_split[1], ",");
        int const u = std::stoi(first_split[0]);
        for (auto const& s : second_split) {
            int const v = std::stoi(s);
            A[u].push_back(v);
            A[v].push_back(u);
        }
    }
    return A;
}

int solve(unordered_map<int, vector<int>> const& A) {
    // find lights in the exterior borders:
    vector<int> exterior_lights;
    for (auto const& [u, neighbors] : A)
        if (neighbors.size() <= 3) exterior_lights.push_back(u);
    // search:
    unordered_set<int> seen;
    for (int const u : exterior_lights) seen.insert(u);
    vector<int> v0 = exterior_lights;
    while (v0.size()) {
        vector<int> v1;
        for (int const u : v0) for (int const v : A.at(u))
            if (!seen.contains(v)) {
                v1.push_back(v);
                seen.insert(v);
            }
        if (v1.size() == 1) return v1[0];
        v0 = std::move(v1);
    }
    return -1;
}
