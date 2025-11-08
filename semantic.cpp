#include "semantic.hpp"
#include <stdexcept>

namespace minisqlpp {

static void check_expr(const ExprPtr&, const SemanticContext&) {
    // keep minimal for now
}

void check_select(const SelectStmt& stmt, const SemanticContext& ctx) {
    if (!ctx.symbols) return;
    auto t = ctx.symbols->get_table(stmt.from.name);
    if (!t) throw std::runtime_error("unknown table " + stmt.from.name);

    for (auto& it : stmt.items) {
        if (it.expr) check_expr(it.expr, ctx);
    }
    if (stmt.where) check_expr(*stmt.where, ctx);
}

}
