#pragma once
#include <memory>
#include <string>
#include <vector>
#include <functional>
#include "ast.hpp"

namespace minisqlpp {

enum class NodeKind {
    Scan,
    Filter,
    Project
};

struct PlanNode {
    NodeKind kind;
    std::string table;
    std::vector<std::string> columns;
    ExprPtr predicate;
    std::vector<std::shared_ptr<PlanNode>> children;
};

using PlanPtr = std::shared_ptr<PlanNode>;

PlanPtr build_plan(const SelectStmt& stmt);

struct CsvRow {
    std::vector<std::string> cols;
};

using CsvTableLoader = std::function<std::vector<CsvRow>(const std::string&)>;

std::vector<CsvRow> eval_on_csv(const PlanPtr& plan, CsvTableLoader loader);

std::string to_sql_oracle(const PlanPtr& plan);
std::string to_sql_sqlite(const PlanPtr& plan);

}
