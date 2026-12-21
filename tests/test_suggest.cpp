#include <sstream>

#include "../src/suggest.hpp"
#include "check.hpp"

using namespace fl;

static Item mk(const char* target, const char* answer) {
    Item it;
    parse_date("2026-11-02", it.date);
    it.learner = "mira";
    it.deck = "common";
    it.target = target;
    it.answer = answer;
    it.ms = 3000;
    it.lps = 3.0;
    return it;
}

static void test_words() {
    std::istringstream in("# header\nanna\nBob\n\nanna\nrock-star\nzoe 2\n");
    std::vector<std::string> skipped;
    auto w = load_words(in, skipped);
    CHECK(w.size() == 2);
    CHECK(w[0] == "ANNA");
    CHECK(w[1] == "BOB");
    CHECK(skipped.size() == 2);
}

static void test_weakness() {
    LetterStat none;
    CHECK_NEAR(letter_weakness(none), 0.15);
    LetterStat bad;
    bad.attempts = 20;
    bad.correct = 5;
    LetterStat good;
    good.attempts = 20;
    good.correct = 20;
    CHECK(letter_weakness(bad) > letter_weakness(good));
    CHECK(letter_weakness(bad) > 0.5);
}

static void test_suggest() {
    // learner always swaps M for N, everything else fine
    std::vector<Item> items;
    for (int i = 0; i < 10; i++) items.push_back(mk("MAT", "NAT"));
    for (int i = 0; i < 10; i++) items.push_back(mk("CAT", "CAT"));
    Stats st = aggregate(items, Filter{});

    std::vector<std::string> words = {"CAT", "DOG", "MOM", "MAN"};
    auto s = suggest(st, words, 3);
    CHECK(s.size() == 3);
    CHECK(s[0].word == "MOM");  // two Ms
    CHECK(s[0].weak == "M");
    CHECK(s[2].word != "CAT");

    // count larger than the list is fine
    CHECK(suggest(st, words, 50).size() == 4);
}

static void test_double_bonus() {
    // learner never manages the second letter of a double
    std::vector<Item> items;
    for (int i = 0; i < 10; i++) items.push_back(mk("ANNA", "ANA"));
    Stats st = aggregate(items, Filter{});
    CHECK(st.doubles.attempts == 10);
    CHECK(st.doubles.correct == 0);

    // same letters, one with a double and one without
    auto s = suggest(st, {"BOMT", "BOOT"}, 2);  // none of these letters were seen
    CHECK(s[0].word == "BOOT");
    CHECK(s[0].score > s[1].score);
}

static void test_crlf_words() {
    std::istringstream in("anna \r\nbob\r\n");
    std::vector<std::string> skipped;
    auto w = load_words(in, skipped);
    CHECK(w.size() == 2);
    CHECK(skipped.empty());
}

int main() {
    test_double_bonus();
    test_crlf_words();
    test_words();
    test_weakness();
    test_suggest();
    TEST_MAIN_END();
}
