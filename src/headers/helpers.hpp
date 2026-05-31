#include <vector>
#include <iostream>
#include <sstream>
class Helpers {
    public:
    static std::vector<std::string> split(const std::string& line, char delimiter);

    static bool is_prefix(const std::string& s, const std::string& of);
};