#include "symbol_table.hpp"

namespace minisqlpp {

void SymbolTable::add_table(TableInfo t) {
    tables_.emplace(t.name, std::move(t));
}

std::optional<TableInfo> SymbolTable::get_table(const std::string& name) const {
    auto it = tables_.find(name);
    if (it == tables_.end()) return std::nullopt;
    return it->second;
}

}
