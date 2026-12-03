#include <algorithm>
#include <print>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

using std::pair;
using std::string;
using std::string_view;
using std::unordered_map;

using std::getline;

using std::size_t;

int solve_part_one(string const& input) {
    constexpr string_view color_pattern = "roygbv";
    constexpr int L = color_pattern.length();

    static auto color_indices = [&](){
        unordered_map<char, int> color_indices;
        for (size_t i = 0; i < color_pattern.length(); i++)
            color_indices[color_pattern[i]] = i;
        return color_indices;
    }();

    int ans = 0;
    char current_color = 'r';
    for (const char c : input) {
        // Distance considering that going to the same color requires no travel:
        const auto d = (color_indices[c] - color_indices[current_color] + L) % L; 
        // Adjust that travelling to the same color requires going to the next one:
        const auto e = d ? d : L;
        ans += e;
        current_color = color_pattern[(color_indices[current_color] + e) % L];
    }
    return ans;
}

int main() {
    string input;
    getline(std::cin, input);
    pair<int, int> ans{0, 0};

    ans.first = solve_part_one(input);

    constexpr string_view shifted_pattern = "oygbvr";
    std::ranges::sort(input, std::greater{}, [&shifted_pattern](char c) { return shifted_pattern.find(c); });
    ans.second = solve_part_one(input);

    std::println("Part one: {}\nPart two: {}", ans.first, ans.second);
}
