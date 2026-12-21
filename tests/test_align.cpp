#include "../src/align.hpp"
#include "check.hpp"

using namespace fl;

int main() {
    CHECK(render_ops(align("HELLO", "HELLO")) == "H E L L O");
    CHECK(render_ops(align("MAN", "NAN")) == "M>N A N");

    // dropped double letter: the second L is the one that is missed
    CHECK(render_ops(align("HELLO", "HELO")) == "H E L L- O");

    // extra letter at the end
    CHECK(render_ops(align("CAT", "CATS")) == "C A T +S");

    // nothing typed = every letter missed
    auto ops = align("ANNA", "");
    CHECK(ops.size() == 4);
    for (auto& o : ops) CHECK(o.op == Op::Missed);

    // a dropped first letter must not shift the rest into substitutions
    CHECK(render_ops(align("BREAD", "READ")) == "B- R E A D");

    // empty target is not valid input but should not crash
    CHECK(align("", "").empty());
    CHECK(align("", "AB").size() == 2);

    TEST_MAIN_END();
}
