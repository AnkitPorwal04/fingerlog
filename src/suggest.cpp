#include "suggest.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <set>

#include "csv.hpp"

namespace fl {

double letter_weakness(const LetterStat& ls) {
    // pretend we saw 5 attempts at 85% before the first real one
    const double prior = 0.85, k = 5.0;
    double acc = (ls.correct + prior * k) / (ls.attempts + k);
    return 1.0 - acc;
}

std::vector<std::string> load_words(std::istream& in, std::vector<std::string>& skipped) {
    std::vector<std::string> words;
    std::set<std::string> seen;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        std::string w;
        bool ok = true;
        for (char c : line) {
            if (!std::isalpha(static_cast<unsigned char>(c))) {
                ok = false;
                break;
            }
            w += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        if (!ok) {
            skipped.push_back(line);
            continue;
        }
        if (seen.insert(w).second) words.push_back(w);
    }
    return words;
}

std::vector<Suggestion> suggest(const Stats& st, const std::vector<std::string>& words,
                                int count) {
    double weak[26];
    for (int i = 0; i < 26; i++) weak[i] = letter_weakness(st.letters[i]);
    double dbl_weak = st.doubles.attempts >= 5 ? letter_weakness(st.doubles) : 0.0;

    // a letter counts as weak when it is clearly worse than this learner's average
    double avg = 0;
    for (int i = 0; i < 26; i++) avg += weak[i];
    avg /= 26;
    const double weak_cut = avg + 0.05;

    std::vector<Suggestion> all;
    for (auto& w : words) {
        Suggestion s;
        s.word = w;
        std::set<char> weak_letters;
        double sum = 0;
        bool has_double = false;
        for (size_t i = 0; i < w.size(); i++) {
            double x = weak[w[i] - 'A'];
            sum += x;
            if (x > weak_cut) weak_letters.insert(w[i]);
            if (i > 0 && w[i] == w[i - 1]) has_double = true;
        }
        // sqrt so long words don't win just for being long
        s.score = sum / std::sqrt(double(w.size()));
        if (has_double) s.score += 0.5 * dbl_weak;
        s.weak = std::string(weak_letters.begin(), weak_letters.end());
        all.push_back(s);
    }
    std::stable_sort(all.begin(), all.end(), [](const Suggestion& a, const Suggestion& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.word < b.word;
    });
    if (count >= 0 && all.size() > static_cast<size_t>(count)) all.resize(count);
    return all;
}

}  // namespace fl
