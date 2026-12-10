#include <array>
#include <cassert>
#include <cstdint>
#include <exception>
#include <iostream>
#include <print>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using std::array;
using std::pair;
using std::string;
using std::string_view;
using std::unordered_map;
using std::unordered_set;
using std::vector;

using std::uint64_t;

void read_input();
void solve();

int main() {
    read_input();
    solve();
}

vector<string> input;
int R, C;

void read_input() {
    std::string line;
    while (std::getline(std::cin, line)) {
        input.push_back(line);
    }
}

bool is_resolved(int r, int c) {
    return input[r][c] != '.' && input[r][c] != '#';
}

int count_resolved_neighbors(int r, int c) {
    int ans = 0;
    array<array<int, 2>, 4> const deltas = {array<int, 2>{0,-1}, {0,1}, {1,0}, {-1,0}};
    for (auto const& delta : deltas) {
        int const rr = r + delta[0];
        int const cc = c + delta[1];
        if (rr < 0 || cc < 0 || rr >= R || cc >= C) continue;
        ans += is_resolved(rr, cc);
    }
    assert(0 <= ans && ans <= 2);
    return ans;
}

enum class EAround {
    ABOVE,
    RIGHT,
    BELOW,
    LEFT
};

unordered_set<EAround> get_connectable_traces(int r, int c) {
    if (r < 0 || c < 0 || r >= R || c >= C) return {};
    if (input[r][c] != '.') return {};
    unordered_set<EAround> ans;
    using enum EAround;
    int non_dot_count = 0;
    if (r > 0) {
        char const ch = input[r-1][c];
        if (ch == '.' || ch == '|' || ch == 'F' || ch == '7') {
            ans.insert(ABOVE);
            non_dot_count += ch != '.';
        }
    }
    if (c < C-1) {
        char const ch = input[r][c+1];
        if (ch == '.' || ch == '-' || ch == '7' || ch == 'J') {
            ans.insert(RIGHT);
            non_dot_count += ch != '.';
        }
    }
    if (r < R-1) {
        char const ch = input[r+1][c];
        if (ch == '.' || ch == '|' || ch == 'L' || ch == 'J') {
            ans.insert(BELOW);
            non_dot_count += ch != '.';
        }
    }
    if (c > 0) {
        char const ch = input[r][c-1];
        if (ch == '.' || ch == '-' || ch == 'F' || ch == 'L') {
            ans.insert(LEFT);
            non_dot_count += ch != '.';
        }
    }
    //assert(0 <= non_dot_count && non_dot_count <= 2);
    if (!(0 <= non_dot_count && non_dot_count <= 2)) {
        throw std::exception{};
    }
    if (non_dot_count == 2 && ans.size() > 2) {
        if (r > 0) {
            char const ch = input[r-1][c];
            if (ch == '.') {
                ans.erase(ABOVE);
            }
        }
        if (c < C-1) {
            char const ch = input[r][c+1];
            if (ch == '.') {
                ans.erase(RIGHT);
            }
        }
        if (r < R-1) {
            char const ch = input[r+1][c];
            if (ch == '.') {
                ans.erase(BELOW);
            }
        }
        if (c > 0) {
            char const ch = input[r][c-1];
            if (ch == '.') {
                ans.erase(LEFT);
            }
        }
        assert(ans.size() == 2);
    }
    return ans;
}

void fill_surely() {
    bool updated = false;
    do {
        updated = false;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (input[r][c] != '.') continue;
            auto const traces_around = get_connectable_traces(r, c);
            if (traces_around.size() == 2) {
                using enum EAround;
                if (traces_around.contains(ABOVE)) {
                    if (traces_around.contains(BELOW)) {
                        input[r][c] = '|';
                    } else if (traces_around.contains(RIGHT)) {
                        input[r][c] = 'L';
                    } else {
                        assert(traces_around.contains(LEFT));
                        input[r][c] = 'J';
                    }
                } else if (traces_around.contains(BELOW)) {
                    if (traces_around.contains(RIGHT)) {
                        input[r][c] = 'F';
                    } else {
                        assert(traces_around.contains(LEFT));
                        input[r][c] = '7';
                    }
                } else if (traces_around.contains(LEFT)) {
                    assert(traces_around.contains(RIGHT));
                    input[r][c] = '-';
                }
                updated = true;
            } else {
                if (traces_around.size() < 2) {
                    throw std::exception{};
                }
            }
        }
    } while (updated);
}

uint64_t evaluate() {
    uint64_t ans = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        uint64_t const position_factor = 1 + r + 1000*c;
        switch (input[r][c]) {
        case '|':
            ans += 2 * position_factor;
            break;
        case '-':
            ans += 3 * position_factor;
            break;
        case 'F':
            ans += 5 * position_factor;
            break;
        case '7':
            ans += 7 * position_factor;
            break;
        case 'L':
            ans += 11 * position_factor;
            break;
        case 'J':
            ans += 13 * position_factor;
            break;
        }
    }
    return ans;
}

bool recurse();

bool is_singly_connected();

bool find_small_loop();

void solve() {
    pair<uint64_t, uint64_t> ans;
    R = static_cast<int>(input.size());
    C = static_cast<int>(input[0].length());

    // For each of the corners, there's only one option.
    if (input[0][0]     == '.') input[0][0]     = 'F';
    if (input[0][C-1]   == '.') input[0][C-1]   = '7';
    if (input[R-1][0]   == '.') input[R-1][0]   = 'L';
    if (input[R-1][C-1] == '.') input[R-1][C-1] = 'J';

    fill_surely();

    ans.first = evaluate();
    std::println("Part one: {}", ans.first);

    assert(recurse());
    ans.second = evaluate();
    std::println("Part two: {}", ans.second);
}

void filter(int r, int c, unordered_set<char>& possibilities) {
    if (c > 0) {
        if (possibilities.contains('F')) {
            if (input[r][c-1] == 'L') possibilities.erase('F');
            if (input[r][c-1] == '-') possibilities.erase('F');
            if (input[r][c-1] == 'F') possibilities.erase('F');
        }
    }
    if (r > 0) {
        if (possibilities.contains('F')) {
            if (input[r-1][c] == '|') possibilities.erase('F');
            if (input[r-1][c] == '7') possibilities.erase('F');
            if (input[r-1][c] == 'F') possibilities.erase('F');
        }
    }
}

bool recurse() {
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] != '.') continue;
        auto const traces_around = get_connectable_traces(r, c);
        assert(3 <= traces_around.size() && traces_around.size() <= 4);
        unordered_set<char> possibilities;
        if (traces_around.size() == 4) {
            possibilities = unordered_set<char>{'|', '-', 'F', '7', 'L', 'J'};
        } else {
            using enum EAround;
            if (!traces_around.contains(ABOVE)) {
                possibilities = unordered_set<char>{'-', 'F', '7'};
            } else if (!traces_around.contains(RIGHT)) {
                possibilities = unordered_set<char>{'|', '7', 'J'};
            } else if (!traces_around.contains(LEFT)) {
                possibilities = unordered_set<char>{'|', 'F', 'L'};
            } else {
                assert(!traces_around.contains(BELOW));
                possibilities = unordered_set<char>{'-', 'L', 'J'};
            }
        }
        filter(r, c, possibilities);
        for (char const option : possibilities) {
            vector<string> const input_backup = input;
            input[r][c] = option;
            try {
                fill_surely();
            } catch (std::exception const&) {
                input = input_backup;
                continue;
            }
            if (find_small_loop()) {
                input = input_backup;
                continue;
            }
            try {
                bool const b = recurse();
                if (b) return true;
                input = input_backup;
            } catch (std::exception const&) {
                input = input_backup;
            }
        }
        return false;
    }
    return is_singly_connected();
}

bool update_indices_in_loop(int& r, int& c, int& rr, int& cc) {
    switch(input[rr][cc]) {
    case '|':
        assert((r == rr-1 && c == cc) || (r == rr+1 && c == cc));
        if (r == rr-1) {
            r = rr;
            rr = rr+1;
        } else {
            r = rr;
            rr = rr-1;
        }
        break;

    case '-':
        assert((r == rr && c == cc-1) || (r == rr && c == cc+1));
        if (c == cc-1) {
            c = cc;
            cc = cc+1;
        } else {
            c = cc;
            cc = cc-1;
        }
        break;

    case 'F':
        if(!((r == rr && c == cc+1) || (r == rr+1 && c == cc))) return false;
        if (r == rr && c == cc+1) {
            r = rr, c = cc;
            rr = rr+1;
        } else {
            r = rr, c = cc;
            cc = cc+1;
        }
        break;

    case '7':
        assert((r == rr && c == cc-1) || (r == rr+1 && c == cc));
        if (r == rr && c == cc-1) {
            r = rr, c = cc;
            rr = rr+1;
        } else {
            r = rr, c = cc;
            cc = cc-1;
        }
        break;

    case 'L':
        assert((r == rr && c == cc+1) || (r == rr-1 && c == cc));
        if (r == rr && c == cc+1) {
            r = rr, c = cc;
            rr = rr-1;
        } else {
            r = rr, c = cc;
            cc = cc+1;
        }
        break;

    case 'J':
        assert((r == rr && c == cc-1) || (r == rr-1 && c == cc));
        if (r == rr && c == cc-1) {
            r = rr, c = cc;
            rr = rr-1;
        } else {
            r = rr, c = cc;
            cc = cc-1;
        }
        break;

    default:
        assert(false);
    }
    return true;
}

bool is_singly_connected() {
    unordered_map<int, unordered_set<int>> seen;
    seen.emplace(0, unordered_set{C-1});
    int r = 0, c = C-1;
    assert(input[r][c] == '7');
    int rr = 0, cc = C-2;
    int num_obstructed = 0;
    for (string const& line : input) {
        for (char const c : line) num_obstructed += c == '#';
    }
    for (;;) {
        if (seen[rr].contains(cc)) {
            int seen_size = 0;
            for (auto const& [_,s] : seen) seen_size += s.size();
            return seen_size == R*C - num_obstructed;
        }
        seen[rr].insert(cc);
        if (!update_indices_in_loop(r, c, rr, cc)) return false;
        if (r < 0 || c < 0 || r >= R || c >= C) return false;
    }
    assert(false);
    return false;
}

bool find_small_loop(int r, int c, int rr, int cc) {
    assert(input[r][c] != '.' && input[r][c] != '#' && input[rr][cc] != '.' && input[rr][cc] != '#');
    unordered_map<int, unordered_set<int>> seen;
    seen.emplace(r, unordered_set{c});
    int num_obstructed = 0;
    for (string const& line : input) {
        for (char const c : line) num_obstructed += c == '#';
    }
    for (;;) {
        if (seen[rr].contains(cc)) {
            // loop found!
            int seen_size = 0;
            for (auto const& [_,s] : seen) seen_size += s.size();
            assert(seen_size <= R*C - num_obstructed);
            return seen_size < R*C - num_obstructed;
        }
        seen[rr].insert(cc);
        update_indices_in_loop(r, c, rr, cc);
        if (input[rr][cc] == '.') return false;
        assert (!(r < 0 || c < 0 || r >= R || c >= C));
    }
    assert(false);
    return false;
}

bool find_small_loop() {
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] == '.' || input[r][c] == '#') continue;
        switch(input[r][c]) {
        case '|':
            assert(r > 0 && r < R-1);
            if (input[r-1][c] == '|' || input[r-1][c] == 'F' || input[r-1][c] == '7') {
                if (find_small_loop(r, c, r-1, c)) return true;
            }
            if (input[r+1][c] == '|' || input[r+1][c] == 'L' || input[r+1][c] == 'J') {
                if (find_small_loop(r, c, r+1, c)) return true;
            }
            break;

        case '-':
            assert(c > 0 && c < C-1);
            if (input[r][c-1] == '-' || input[r][c-1] == 'F' || input[r][c-1] == 'L') {
                if (find_small_loop(r, c, r, c-1)) return true;
            }
            if (input[r][c+1] == '-' || input[r][c+1] == '7' || input[r][c+1] == 'J') {
                if (find_small_loop(r, c, r, c+1)) return true;
            }
            break;

        case 'F':
            assert(r < R-1 && c < C-1);
            if (input[r+1][c] == '|' || input[r+1][c] == 'L' || input[r+1][c] == 'J') {
                if (find_small_loop(r, c, r+1, c)) return true;
            }
            if (input[r][c+1] == '-' || input[r][c+1] == '7' || input[r][c+1] == 'J') {
                if (find_small_loop(r, c, r, c+1)) return true;
            }
            break;

        case '7':
            assert(r < R-1 && C > 0);
            if (input[r+1][c] == '|' || input[r+1][c] == 'L' || input[r+1][c] == 'J') {
                if (find_small_loop(r, c, r+1, c)) return true;
            }
            if (input[r][c-1] == '-' || input[r][c-1] == 'F' || input[r][c-1] == 'L') {
                if (find_small_loop(r, c, r, c-1)) return true;
            }
            break;

        case 'L':
            assert(r > 0 && c < C-1);
            if (input[r-1][c] == '|' || input[r-1][c] == 'F' || input[r-1][c] == '7') {
                if (find_small_loop(r, c, r-1, c)) return true;
            }
            if (input[r][c+1] == '-' || input[r][c+1] == '7' || input[r][c+1] == 'J') {
                if (find_small_loop(r, c, r, c+1)) return true;
            }
            break;

        case 'J':
            assert(r > 0 && c > 0);
            if (input[r-1][c] == '|' || input[r-1][c] == 'F' || input[r-1][c] == '7') {
                if (find_small_loop(r, c, r-1, c)) return true;
            }
            if (input[r][c-1] == '-' || input[r][c-1] == 'F' || input[r][c-1] == 'L') {
                if (find_small_loop(r, c, r, c-1)) return true;
            }
            break;

        default:
            assert(false);
        }
    }
    return false;
}
