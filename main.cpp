#include <iostream>
#include "parser.hpp"
#include "symbol_table.hpp"
#include "semantic.hpp"
#include "ir.hpp"
#include "optimizer.hpp"
#include "explain.hpp"
#include "backends.hpp"

using namespace minisqlpp;

int main() {
    std::string sql = "SELECT id FROM users";
    auto stmt = parse(sql);

    SymbolTable sym;
    TableInfo t;
    t.name = "users";
    t.columns["id"] = ColumnInfo{"id", "int"};
    sym.add_table(t);

    SemanticContext ctx{&sym};
    check_select(stmt, ctx);

    auto plan = build_plan(stmt);
    auto opt = optimize(plan);

    std::cout << explain(opt) << "\n";

    BackendRegistry reg;
    reg.register_backend(std::make_shared<OracleBackend>());
    reg.register_backend(std::make_shared<SQLiteBackend>());

    if (auto be = reg.get("sqlite")) {
        std::cout << be->emit_sql(opt) << "\n";
    }

    return 0;
}
