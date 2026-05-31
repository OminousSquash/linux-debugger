#include "headers/helpers.hpp"

bool Helpers::is_prefix(const std::string& s, const std::string& of) {
    if (s.size() > of.size()) {
        return false;
    }
    return std::equal(s.begin(), s.end(), of.begin());
}

std::vector<std::string> Helpers::split(const std::string& s, char delimter) {
    std::vector<std::string> result;
    std::stringstream ss{s};
    std::string word;
    while(getline(ss, word, delimter)) {
        result.push_back(word);
    }
    return result;
}