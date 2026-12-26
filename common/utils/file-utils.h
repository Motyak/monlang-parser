#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <utils/mystl/mystring.h>

#include <fstream>

class CantOpenFileException : std::exception {
  public:
    my::string filename;
    CantOpenFileException(const my::string& filename) : std::exception(), filename(filename){}
    const char* what() const noexcept override {
        return ("Failed to open file `" + filename + "`").c_str();
    }
};

inline my::string slurp_file(my::string filename) {
    auto file = std::ifstream(filename.c_str());

    if (!file.is_open()) {
        throw CantOpenFileException(filename);
    }

    return my::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

#endif // FILE_UTILS_H
