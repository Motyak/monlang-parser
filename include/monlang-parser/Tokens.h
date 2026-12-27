/*
    standalone header, no .cpp
*/

#ifndef TOKENS_H
#define TOKENS_H

#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#include <cstdint>

using TokenId = size_t;

struct TokenPosition {
    size_t i; // nth byte (stringstream absolute index)
    size_t line; // nth line (LF separated)
    size_t column; // nth utf8 character
    TokenPosition() : i(0), line(0), column(0){}
    TokenPosition(size_t i, size_t line, size_t column) : i(i), line(line), column(column){}
    operator size_t() { return i; }
};

struct Token {
    my::string name;
    TokenPosition start;
    TokenPosition end;

    bool is_malformed = false;
    TokenPosition err_start = {}; // only malformed token, not necessarily equal to start
    my::string err_fmt = "";
};

class Tokens {
  public:
    my::vector<Token> _vec; // the list of tokens
    my::vector<Token> traceback; // stack of malformed tokens
    
    Token& operator[](TokenId id){return _vec.at(id);}
    const Token& get(TokenId id) const {return _vec.at(id);}
    size_t size() const{return _vec.size();}
};

#endif // TOKENS_H
