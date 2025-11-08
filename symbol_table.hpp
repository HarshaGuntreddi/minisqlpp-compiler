#pragma once
#include <string>
#include <unordered_map>
#include <optional>

namespace minisqlpp {

struct ColumnInfo {
    std::string name;
    std::string type;
};

struct TableInfo {
    std::string name;
    std::unordered_map<std::string, ColumnInfo> columns;
};

class SymbolTable {
public:
    void add_table(TableInfo t);
    std::optional<TableInfo> get_table(const std::string& name) const;

private:
    std::unordered_map<std::string, TableInfo> tables_;
};

}
