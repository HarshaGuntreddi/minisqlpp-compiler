#pragma once
#include "ast.hpp"
#include "symbol_table.hpp"

namespace minisqlpp {

struct SemanticContext {
    const SymbolTable* symbols{};
};

void check_select(const SelectStmt& stmt, const SemanticContext& ctx);

}
