#include <cctype>
#include <string>

static bool is_vowel(char ch) {
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

// true, если слово начинается и оканчивается гласной английской буквой.
bool filter_word(const std::string& word) {
    if (word.empty()) return false;
    return is_vowel(word.front()) && is_vowel(word.back());
}
