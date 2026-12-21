#pragma once
#include <istream>
#include <string>
#include <vector>

#include "stats.hpp"

namespace fl {

struct Suggestion {
    std::string word;  // uppercase
    double score = 0;
    std::string weak;  // the weak letters in this word, e.g. "MN"
};

// 0 = never wrong, 1 = always wrong. Letters we know nothing about get a mild default
// so a fresh learner doesn't get nonsense.
double letter_weakness(const LetterStat& ls);

// one word per line, # comments allowed. Words with anything but letters are
// reported in `skipped` and left out.
std::vector<std::string> load_words(std::istream& in, std::vector<std::string>& skipped);

// best `count` words to practise next, highest score first
std::vector<Suggestion> suggest(const Stats& st, const std::vector<std::string>& words,
                                int count);

}  // namespace fl
