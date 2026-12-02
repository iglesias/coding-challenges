#include <iostream>
#include <iterator>
#include <flat_set>
#include <print>
#include <string>
#include <unordered_map>
#include <utility>

using std::flat_set;
using std::pair;
using std::unordered_map;

int main() {
    std::unordered_map<int, int> histogram;
    {
        std::string line;
        while (std::getline(std::cin, line)) {
            histogram[std::stoi(line)]++;
        }
    }

    flat_set<pair<int, int>> k_most_common;
    flat_set<pair<int, int>> k_least_common;

    auto it = histogram.cbegin();
    for (int i = 0; i < 3; i++, it++) {
        auto const& [id, freq] = *it;
        auto const item = std::make_pair(freq, id);
        k_most_common.emplace(item);
        k_least_common.emplace(item);
    }
    for (; it != histogram.cend(); it++) {
        auto const& [id, freq] = *it;
        const auto b = k_most_common.cbegin();
        if (b->first < freq) {
            k_most_common.erase(b);
            k_most_common.emplace(freq, id);
        }

        const auto rb = k_least_common.crbegin();
        if (rb->first > freq) {
            k_least_common.erase(std::next(rb).base());
            k_least_common.emplace(freq, id);
        }
    }
    pair<long long, long long> ans{1, 1};
    for (auto const& [_, id] : k_most_common)  ans.first  *= id;
    for (auto const& [_, id] : k_least_common) ans.second *= id;

    std::println("Part one: {}\nPart two: {}", ans.first, ans.second);
}
