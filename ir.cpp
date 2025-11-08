#include "ir.hpp"
#include "ast.hpp"

namespace minisqlpp {

PlanPtr build_plan(const SelectStmt& stmt) {
    auto scan = std::make_shared<PlanNode>();
    scan->kind = NodeKind::Scan;
    scan->table = stmt.from.name;

    auto proj = std::make_shared<PlanNode>();
    proj->kind = NodeKind::Project;
    for (auto& it : stmt.items) {
        if (auto c = std::dynamic_pointer_cast<ColumnRef>(it.expr)) {
            proj->columns.push_back(c->column);
        }
    }

    if (stmt.where) {
        auto filter = std::make_shared<PlanNode>();
        filter->kind = NodeKind::Filter;
        filter->predicate = *stmt.where;
        filter->children.push_back(scan);
        proj->children.push_back(filter);
    } else {
        proj->children.push_back(scan);
    }

    return proj;
}

std::vector<CsvRow> eval_on_csv(const PlanPtr&, CsvTableLoader) {
    return {};
}

std::string to_sql_oracle(const PlanPtr&) {
    return "/* oracle sql */";
}

std::string to_sql_sqlite(const PlanPtr&) {
    return "/* sqlite sql */";
}

}
