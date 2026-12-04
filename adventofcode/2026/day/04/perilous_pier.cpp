#include <iostream>
#include <print>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using std::pair;
using std::string;
using std::string_view;
using std::vector;

using std::size_t;

int solve(string const& str) {
    for (size_t try_length = 1; try_length < str.length(); try_length++)
        for (size_t i = 0; i < str.length(); i++) {
            if (i + try_length > str.length()) break;
            string candidate = str.substr(i, try_length);
            bool mismatch_found = false;
            for (size_t j = 0; j < str.length() && !mismatch_found; j += try_length)
                for (size_t k = j, l = 0;
                     k < str.length() && l < candidate.length() && !mismatch_found;
                     k++, l++)
                {
                    if (str[k] == '?') continue;
                    if (candidate[l] == '?') candidate[l] = str[k];
                    mismatch_found = str[k] != candidate[l];
                }

            if (!mismatch_found) return try_length;
        }

    return str.length();
}

int main() {
    vector<string> input;
    {
        string line;
        while (std::getline(std::cin, line)) input.push_back(line);
    }

    pair<int, int> ans;
    for (string const& str : input) ans.first += solve(str);

    string part_two_input;
    for (string const& s : input) part_two_input += s;
    ans.second = solve(part_two_input);
    std::println("Part one: {}\nPart two: {}", ans.first, ans.second);
}
