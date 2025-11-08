#include "lexer.hpp"
#include <cctype>

namespace minisqlpp {

Lexer::Lexer(std::string_view src) : src_(src) {}

void Lexer::skip_ws() {
    while (pos_ < src_.size() && std::isspace((unsigned char)src_[pos_])) {
        if (src_[pos_] == '\n') { line_++; col_ = 1; }
        else { col_++; }
        pos_++;
    }
}

Token Lexer::next() {
    skip_ws();
    if (pos_ >= src_.size()) {
        return {TokenType::End, "", line_, col_};
    }
    char c = src_[pos_++];
    col_++;

    if (std::isalpha((unsigned char)c) || c == '_') {
        pos_--; col_--;
        return identifier_or_kw();
    }
    if (std::isdigit((unsigned char)c)) {
        pos_--; col_--;
        return number();
    }
    if (c == ''') {
        pos_--; col_--;
        return string_lit();
    }

    if (c == ',') return {TokenType::Comma, ",", line_, col_-1};
    if (c == '*') return {TokenType::Star, "*", line_, col_-1};
    if (c == '(') return {TokenType::LParen, "(", line_, col_-1};
    if (c == ')') return {TokenType::RParen, ")", line_, col_-1};

    return {TokenType::End, "", line_, col_};
}

Token Lexer::peek() const {
    Lexer tmp = *this;
    return tmp.next();
}

Token Lexer::identifier_or_kw() {
    std::size_t start = pos_;
    while (pos_ < src_.size() && (std::isalnum((unsigned char)src_[pos_]) || src_[pos_] == '_')) {
        pos_++; col_++;
    }
    std::string text(src_.substr(start, pos_ - start));
    std::string upper;
    for (char ch : text) upper.push_back((char)std::toupper((unsigned char)ch));

    if (upper == "SELECT") return {TokenType::Select, text, line_, col_};
    if (upper == "FROM")   return {TokenType::From, text, line_, col_};
    if (upper == "WHERE")  return {TokenType::Where, text, line_, col_};
    if (upper == "AND")    return {TokenType::And, text, line_, col_};
    if (upper == "OR")     return {TokenType::Or, text, line_, col_};

    return {TokenType::Identifier, text, line_, col_};
}

Token Lexer::number() {
    std::size_t start = pos_;
    while (pos_ < src_.size() && std::isdigit((unsigned char)src_[pos_])) {
        pos_++; col_++;
    }
    std::string text(src_.substr(start, pos_ - start));
    return {TokenType::Number, text, line_, col_};
}

Token Lexer::string_lit() {
    pos_++; col_++;
    std::size_t start = pos_;
    while (pos_ < src_.size() && src_[pos_] != ''') {
        pos_++; col_++;
    }
    std::string text(src_.substr(start, pos_ - start));
    if (pos_ < src_.size()) { pos_++; col_++; }
    return {TokenType::String, text, line_, col_};
}

std::vector<Token> lex_all(std::string_view src) {
    Lexer lx(src);
    std::vector<Token> out;
    while (true) {
        auto t = lx.next();
        out.push_back(t);
        if (t.type == TokenType::End) break;
    }
    return out;
}

}
