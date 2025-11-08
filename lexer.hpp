#pragma once
#include <string_view>
#include <vector>
#include "token.hpp"

namespace minisqlpp {

class Lexer {
public:
    explicit Lexer(std::string_view src);

    Token next();
    Token peek() const;

private:
    std::string_view src_;
    std::size_t pos_{0};
    std::size_t line_{1};
    std::size_t col_{1};

    void skip_ws();
    Token identifier_or_kw();
    Token number();
    Token string_lit();
};

std::vector<Token> lex_all(std::string_view src);

}
