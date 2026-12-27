#ifndef STR_UTILS_H
#define STR_UTILS_H

#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#include <vector>
#include <sstream>

inline my::string replace_all(const my::string& str, const my::string& from, const my::string& to)
{
    my::string _str = str; // working variable, needs to be mutable for ::replace() to work

    size_t start_pos = 0;
    while ((start_pos = _str.find(from, start_pos)) != my::string::npos)
    {
        _str.replace(start_pos, from.length(), to);
        start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
    }
    return _str;
}

#define escape_antislashes(str) \
    replace_all(str, my::string(1, '\\'), "\\\\")

#define escape_newlines(str) \
    replace_all(str, my::string(1, '\n'), "\\n")

#define escape_double_quotes(str) \
    replace_all(str, my::string(1, '"'), "\\\"")

inline my::vector<my::string> split(const my::string& str, const my::string& delim) {
    my::vector<my::string> res;

    size_t start_pos = 0;
    size_t end_pos = 0;
    while ((end_pos = str.find(delim, start_pos)) != my::string::npos)
    {
        res.push_back(str.substr(start_pos, end_pos - start_pos));

        // setting next start_pos as current end_pos past delim
        start_pos = end_pos + delim.size();
    }
    res.push_back(str.substr(start_pos));

    return res;
}

inline my::vector<my::string> split_in_two(const my::string& str, const my::string& delim) {
    my::vector<my::string> res;

    size_t start_pos = 0;
    size_t end_pos = 0;
    while ((end_pos = str.find(delim, start_pos)) != my::string::npos)
    {
        res.push_back(str.substr(start_pos, end_pos - start_pos));

        // setting next start_pos as current end_pos past delim
        start_pos = end_pos + delim.size();
        break; //
    }
    res.push_back(str.substr(start_pos));

    return res;
}

// to combine with result of split_in_two
template <typename T>
inline std::optional<T> second(const my::vector<T>& vec) {
    return vec.size() == 2? std::make_optional(vec.at(1)) : std::nullopt;
}

template <typename T>
inline my::string join(const my::vector<my::string>& vec, const T& delimiter) {
    std::stringstream ss;
    for (size_t i = 0; i < vec.size(); ++i) {
        if (i != 0) {
            ss << delimiter;
        }
        ss << vec[i];
    }
    return (my::string)ss.str();
}

#define INT2CSTR(num) (std::to_string(num).c_str())

inline my::string rjust(const my::string& str, size_t width, char fillchar=' ') {
    if (str.size() >= width) {
        return str;
    }
    return my::string(width - str.size(), fillchar) + str;
}

inline my::string rjust(size_t nb, size_t width, char fillchar=' ') {
    return rjust((my::string)std::to_string(nb), width, fillchar);
}

#endif // STR_UTILS_H
