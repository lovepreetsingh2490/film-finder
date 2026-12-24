// g++ -std=c++17 tests/test_textutils.cpp -o tests/run && tests/run
#include <cassert>
#include <cctype>
#include <iostream>

#include "../src/TextUtils.h"

int main() {
    // One unit of width per byte.
    auto measure = [](const std::string& s) { return static_cast<float>(s.size()); };

    assert(wrapText("", 10, measure) == "");
    assert(wrapText("the quick brown fox", 9, measure) == "the quick\nbrown fox");
    assert(wrapText("abcdefgh", 3, measure) == "abc\ndef\ngh");
    assert(wrapText("hi abcdefgh yo", 5, measure) == "hi\nabcde\nfgh\nyo");
    assert(wrapText("\xC3\xA9\xC3\xA9", 3, measure) == "\xC3\xA9\n\xC3\xA9");
    assert(urlEncode("Tom & Jerry?") == "Tom%20%26%20Jerry%3F");
    assert(formatRating(7.44f, 12) == "7.4/10 (12 votes)");
    assert(formatRating(0.0f, 0) == "N/A");

    std::cout << "All text tests passed\n";
}
