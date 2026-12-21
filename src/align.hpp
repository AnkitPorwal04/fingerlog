#pragma once
#include <string>
#include <vector>

namespace fl {

enum class Op {
    Match,   // typed the right letter
    Sub,     // typed a different letter (t -> a)
    Missed,  // letter in the target never showed up in the answer
    Extra,   // letter in the answer that was not in the target
};

struct AlignOp {
    Op op;
    char t;  // target letter, 0 for Extra
    char a;  // answer letter, 0 for Missed
};

// Edit-distance alignment of the answer against the target.
// Ties prefer Missed over a diagonal move when walking back from the end, so
// HELLO typed as HELO reports the second L as missed (the double letter).
std::vector<AlignOp> align(const std::string& target, const std::string& answer);

// compact one-line form for debugging: "H E L L- O", subs as "M>N", extras as "+X"
std::string render_ops(const std::vector<AlignOp>& ops);

}  // namespace fl
