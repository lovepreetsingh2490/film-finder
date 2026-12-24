#pragma once

#include <cstdio>
#include <functional>
#include <string>

// Percent-encodes text so it can be placed in a URL query.
inline std::string urlEncode(const std::string& text) {
    std::string encoded;
    for (unsigned char c : text) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            encoded += static_cast<char>(c);
        } else {
            char hex[4];
            std::snprintf(hex, sizeof(hex), "%%%02X", c);
            encoded += hex;
        }
    }
    return encoded;
}

// Breaks text into lines no wider than maxWidth, as measured by measure().
// Words wider than a whole line are split, never inside a UTF-8 character.
inline std::string wrapText(const std::string& text, float maxWidth,
                            const std::function<float(const std::string&)>& measure) {
    std::string output;
    std::string line;
    std::string word;

    auto pushWord = [&]() {
        if (word.empty()) return;
        const std::string candidate = line.empty() ? word : line + " " + word;
        if (measure(candidate) <= maxWidth) {
            line = candidate;
        } else {
            if (!line.empty()) output += line + "\n";
            line.clear();
            for (size_t i = 0; i < word.size();) {
                size_t next = i + 1;
                while (next < word.size() && (word[next] & 0xC0) == 0x80) ++next;
                const std::string character = word.substr(i, next - i);
                if (!line.empty() && measure(line + character) > maxWidth) {
                    output += line + "\n";
                    line.clear();
                }
                line += character;
                i = next;
            }
        }
        word.clear();
    };

    for (char c : text) {
        if (c == ' ' || c == '\n') {
            pushWord();
        } else {
            word += c;
        }
    }
    pushWord();
    return output + line;
}

// "7.4/10 (1200 votes)", or "N/A" when nobody has voted.
inline std::string formatRating(float rating, int votes) {
    if (votes <= 0) return "N/A";
    char buffer[48];
    std::snprintf(buffer, sizeof(buffer), "%.1f/10 (%d votes)", rating, votes);
    return buffer;
}
