#include <iostream>
#include <print>
#include <string>
#include <utility>
#include <vector>

using std::pair;
using std::string;
using std::vector;

int main() {
    vector<string> input;
    string line;
    while (std::getline(std::cin, line)) {
        input.push_back(line);
    }

    pair<int, int> ans{0, 0};

    int R = input.size(), C = input[0].length();

    // check if four '#' points make a square:

    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] == '.') continue;
        for (int c2 = c+1; c2 < C; c2++) {
            if (input[r][c2] == '#') { // top right corner
                if (r+(c2-c) < R && input[r+(c2-c)][c] == '#' &&
                    input[r+(c2-c)][c2] == '#') ans.first++; 
            }
        }
    }

    ans.second = ans.first;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (input[r][c] == '.') continue;
        // s and contrib denote the size of the square to be checked and
        // how much of that size "is used for rotation"
        for (int s = 2; s < R; s++) {
            for (int contrib = 1; contrib < s; contrib++) {
                // 2nd point
                int try_r = r+contrib, try_c = c+(s-contrib);
                if (!(try_r < R && try_c < C && input[try_r][try_c] == '#')) continue;

                // 3rd point
                try_r += (s-contrib);
                try_c -= contrib;
                if (!(try_r < R && try_c >= 0 && input[try_r][try_c] == '#')) continue;

                // 4th point
                try_r -= contrib;
                try_c -= (s-contrib);
                if (!(try_r >= 0 && try_c >= 0 && input[try_r][try_c] == '#')) continue;

                ans.second++;
            }
        }
    }

    std::println("Part one: {}\nPart two: {}", ans.first, ans.second);
}
