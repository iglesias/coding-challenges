#include <array>
#include <bitset>
#include <cassert>
#include <iostream>
#include <numeric>
#include <print>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

#include <boost/functional/hash.hpp>

using std::array;
using std::bitset;
using std::pair;
using std::queue;
using std::string;
using std::tuple;
using std::unordered_set;
using std::vector;

using std::uint64_t;

pair<uint64_t, uint64_t> ans;

vector<string> input;
int R, C;

bitset<140*140> seen;

array<array<int, 2>, 4> const deltas = {array{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

int move_robot(int r, int c) {
    assert(input[r][c] = '@');
    seen.reset();
    seen.set(r*C + c);
    queue<tuple<int, int, int>> Q;
    Q.emplace(r, c, 0);
    while (!Q.empty()) {
        auto const [x, y, c] = Q.front();
        Q.pop();
        if (input[x][y] == 'S') {
            return c;
        }
        for (auto const& delta : deltas) {
            int const i = x + delta[0];
            int const j = y + delta[1];
            if (i < 0 || j < 0 || i >= R || j >= C) continue;
            if (input[i][j] == '#') continue;
            if (seen.test(i*C + j)) continue;
            seen.set(i*C + j);
            Q.emplace(i, j, c+1);
        }
    }
    assert(false);
    return -1;
}

int solve_part_two() {
    vector<int> robots_positions;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] == '@') {
            robots_positions.push_back(r);
            robots_positions.push_back(c);
        }
    }
    unordered_set<vector<int>, boost::hash<vector<int>>> seenes;
    seenes.insert(robots_positions);
    queue<pair<vector<int>, int>> Q;
    Q.emplace(robots_positions, 0);
    while (!Q.empty()) {
        auto const& [v, c] = Q.front();

        // are all robots at shelters?
        bool flag = false;
        for (int i = 0; i < static_cast<int>(v.size()); i += 2) {
            if (input[v[i]][v[i+1]] != 'S') { flag = true; break; }
        }
        if (!flag) return c;

        for (auto const& delta : deltas) {
            vector<int> w = v;

            for (int i = 0; i < static_cast<int>(v.size()); i += 2) {
                w[i]   += delta[0];
                w[i+1] += delta[1];
                if (input[w[i]][w[i+1]] == '#') {
                    w[i] = v[i];
                    w[i+1] = v[i+1];
                }
            }

            if (seenes.contains(w)) continue;
            seenes.insert(w);
            Q.emplace(w, c+1);
        }

        Q.pop();
    }
    return -1;
}

int solve() {
    R = input.size();
    C = input[0].size();
    vector<int> instructions_count;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] == '@') instructions_count.push_back(move_robot(r, c));
    }
    return std::accumulate(instructions_count.begin(), instructions_count.end(), 0);
}

int main() {
    ans.first = 1;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            ans.first *= solve();
            std::cout << solve_part_two() << ' ';
            input.clear();
        } else {
            input.push_back(line);
        }
    }
    ans.first *= solve();
    std::cout << solve_part_two() << std::endl;
    std::println("Part one: {}", ans.first);
    std::println("Part two: {}", ans.second);
}
