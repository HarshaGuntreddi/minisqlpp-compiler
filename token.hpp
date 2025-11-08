#pragma once
#include <string>

namespace minisqlpp {

enum class TokenType {
    End,
    Identifier,
    Number,
    String,
    Comma,
    Semicolon,
    Star,
    Dot,
    LParen,
    RParen,
    Eq,
    NotEq,
    Lt,
    Gt,
    Le,
    Ge,
    And,
    Or,
    Not,
    Select,
    From,
    Where,
    Join,
    On,
    As,
    Group,
    By,
    Having,
    Order,
    Asc,
    Desc
};

struct Token {
    TokenType type{};
    std::string text;
    std::size_t line{};
    std::size_t col{};
};

}
