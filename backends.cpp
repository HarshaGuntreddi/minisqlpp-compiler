#include "backends.hpp"
#include "ir.hpp"

namespace minisqlpp {

std::string OracleBackend::emit_sql(const PlanPtr& plan) const {
    return to_sql_oracle(plan);
}
std::string SQLiteBackend::emit_sql(const PlanPtr& plan) const {
    return to_sql_sqlite(plan);
}

void BackendRegistry::register_backend(std::shared_ptr<Backend> b) {
    map_[b->name()] = std::move(b);
}

const Backend* BackendRegistry::get(const std::string& name) const {
    auto it = map_.find(name);
    if (it == map_.end()) return nullptr;
    return it->second.get();
}

}
