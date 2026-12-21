#include "align.hpp"

#include <algorithm>

namespace fl {

std::vector<AlignOp> align(const std::string& target, const std::string& answer) {
    size_t n = target.size(), m = answer.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (size_t i = 0; i <= n; i++) dp[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= m; j++) dp[0][j] = static_cast<int>(j);
    for (size_t i = 1; i <= n; i++) {
        for (size_t j = 1; j <= m; j++) {
            int cost = target[i - 1] == answer[j - 1] ? 0 : 1;
            dp[i][j] = std::min({dp[i - 1][j - 1] + cost, dp[i - 1][j] + 1, dp[i][j - 1] + 1});
        }
    }

    std::vector<AlignOp> ops;
    size_t i = n, j = m;
    while (i > 0 || j > 0) {
        if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) {
            ops.push_back({Op::Missed, target[i - 1], 0});
            i--;
        } else if (j > 0 && dp[i][j] == dp[i][j - 1] + 1) {
            ops.push_back({Op::Extra, 0, answer[j - 1]});
            j--;
        } else {
            // diagonal
            bool same = target[i - 1] == answer[j - 1];
            ops.push_back({same ? Op::Match : Op::Sub, target[i - 1], answer[j - 1]});
            i--;
            j--;
        }
    }
    std::reverse(ops.begin(), ops.end());
    return ops;
}

std::string render_ops(const std::vector<AlignOp>& ops) {
    std::string s;
    for (auto& o : ops) {
        if (!s.empty()) s += ' ';
        switch (o.op) {
            case Op::Match: s += o.t; break;
            case Op::Sub: s += o.t; s += '>'; s += o.a; break;
            case Op::Missed: s += o.t; s += '-'; break;
            case Op::Extra: s += '+'; s += o.a; break;
        }
    }
    return s;
}

}  // namespace fl
