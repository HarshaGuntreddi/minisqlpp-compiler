#pragma once
#include <vector>
#include <stdexcept>
#include "token.hpp"
#include "ast.hpp"

namespace minisqlpp {

class ParseError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);

    SelectStmt parse_select();

private:
    const std::vector<Token>& ts_;
    std::size_t pos_{0};

    const Token& peek() const;
    const Token& consume(TokenType t, const char* msg);
    bool match(TokenType t);

    SelectStmt select_stmt();
    SelectItem select_item();
    TableRef table_ref();
    JoinClause join_clause();
    ExprPtr expr();
    ExprPtr primary();
};

SelectStmt parse(std::string_view src);

}
