#pragma once
#include <memory>
#include <string>
#include <vector>
#include <optional>

namespace minisqlpp {

struct Expr;
struct ColumnRef;
struct Literal;
struct BinaryOp;
struct UnaryExpr;
struct FuncCall;

using ExprPtr = std::shared_ptr<Expr>;

enum class BinaryOpKind {
    Eq, NotEq, Lt, Gt, Le, Ge,
    And, Or,
    Add, Sub, Mul, Div
};

enum class UnaryOpKind {
    Neg, Not
};

struct Expr { virtual ~Expr() = default; };

struct ColumnRef : Expr {
    std::string table;
    std::string column;
};

struct Literal : Expr {
    std::string value;
};

struct BinaryOp : Expr {
    BinaryOpKind op;
    ExprPtr left;
    ExprPtr right;
};

struct UnaryExpr : Expr {
    UnaryOpKind op;
    ExprPtr expr;
};

struct FuncCall : Expr {
    std::string name;
    std::vector<ExprPtr> args;
};

struct TableRef {
    std::string name;
    std::string alias;
};

struct SelectItem {
    ExprPtr expr;
    std::string alias;
};

struct JoinClause {
    TableRef table;
    ExprPtr on;
};

struct SelectStmt {
    std::vector<SelectItem> items;
    TableRef from;
    std::vector<JoinClause> joins;
    std::optional<ExprPtr> where;
    std::vector<ExprPtr> group_by;
    std::optional<ExprPtr> having;
};

}
