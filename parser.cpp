#include "parser.hpp"
#include "lexer.hpp"

namespace minisqlpp {

Parser::Parser(const std::vector<Token>& tokens) : ts_(tokens) {}

const Token& Parser::peek() const {
    if (pos_ >= ts_.size()) return ts_.back();
    return ts_[pos_];
}

bool Parser::match(TokenType t) {
    if (peek().type == t) {
        pos_++;
        return true;
    }
    return false;
}

const Token& Parser::consume(TokenType t, const char* msg) {
    if (peek().type != t) throw ParseError(msg);
    return ts_[pos_++];
}

SelectStmt Parser::parse_select() {
    return select_stmt();
}

SelectStmt Parser::select_stmt() {
    consume(TokenType::Select, "expected SELECT");
    SelectStmt s;

    // only simple projections here (flat demo)
    SelectItem it;
    if (match(TokenType::Star)) {
        auto c = std::make_shared<ColumnRef>();
        c->column = "*";
        it.expr = c;
    } else {
        auto id = consume(TokenType::Identifier, "expected column");
        auto c = std::make_shared<ColumnRef>();
        c->column = id.text;
        it.expr = c;
    }
    s.items.push_back(it);

    consume(TokenType::From, "expected FROM");
    auto tname = consume(TokenType::Identifier, "expected table");
    s.from = TableRef{tname.text, tname.text};

    if (match(TokenType::Where)) {
        s.where = primary();
    }

    return s;
}

SelectItem Parser::select_item() { return {}; }
TableRef Parser::table_ref() { return {}; }
JoinClause Parser::join_clause() { return {}; }
ExprPtr Parser::expr() { return primary(); }

ExprPtr Parser::primary() {
    const Token& t = peek();
    if (t.type == TokenType::Identifier) {
        pos_++;
        auto c = std::make_shared<ColumnRef>();
        c->column = t.text;
        return c;
    }
    if (t.type == TokenType::Number || t.type == TokenType::String) {
        pos_++;
        auto lit = std::make_shared<Literal>();
        lit->value = t.text;
        return lit;
    }
    throw ParseError("bad expr");
}

SelectStmt parse(std::string_view src) {
    auto toks = lex_all(src);
    Parser p(toks);
    return p.parse_select();
}

}
