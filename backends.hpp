#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include "ir.hpp"

namespace minisqlpp {

class Backend {
public:
    virtual ~Backend() = default;
    virtual std::string name() const = 0;
    virtual std::string emit_sql(const PlanPtr& plan) const = 0;
};

class OracleBackend : public Backend {
public:
    std::string name() const override { return "oracle"; }
    std::string emit_sql(const PlanPtr& plan) const override;
};

class SQLiteBackend : public Backend {
public:
    std::string name() const override { return "sqlite"; }
    std::string emit_sql(const PlanPtr& plan) const override;
};

class BackendRegistry {
public:
    void register_backend(std::shared_ptr<Backend> b);
    const Backend* get(const std::string& name) const;

private:
    std::unordered_map<std::string, std::shared_ptr<Backend>> map_;
};

}
