#pragma once
#include "ir.hpp"

namespace minisqlpp {

PlanPtr pushdown_selection(const PlanPtr& root);
PlanPtr pushdown_projection(const PlanPtr& root);
PlanPtr fold_constants(const PlanPtr& root);

PlanPtr optimize(const PlanPtr& root);

}
