#include <cstdint>
#include <print>
#include <string_view>
#include <utility>

using std::string;
using std::uint64_t;

char solve(uint64_t idx);

string const seed = "abcde";
int const start = 60;
int const length = 8;

int main() {
    int const ub = 2*(start + length);
    string s(ub, '.');
    for (uint64_t i = 0; i < seed.length(); i++) s[i] = seed[i];
    int l = seed.length();
    for (int N = 1; l < ub; N++, l += N) {
        for (int i = l, n = 0; n < N; i--, n++) {
            s[i] = s[N+n-1];
        }
    }
    std::println("Part one: {}", s.substr(start-1, length));

    string part_two_ans;
    for (uint64_t i = 0; i < length; i++) {
        part_two_ans.push_back(solve(100000000000000 + start + i - 1));
    }
    std::println("Part two: {}", part_two_ans);
}

char solve(uint64_t idx) {
    if (idx < seed.length()) {
        return seed[idx];
    }

    uint64_t acc = 1, M = 1;
    while (seed.length() + acc <= idx) {
        M++;
        acc += M;
    }

    uint64_t const p = seed.length() + acc - 1 - idx;

    return solve((M-1)+p);
}
