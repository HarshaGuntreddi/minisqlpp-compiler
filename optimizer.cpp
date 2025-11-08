#include "optimizer.hpp"

namespace minisqlpp {

PlanPtr pushdown_selection(const PlanPtr& root) { return root; }
PlanPtr pushdown_projection(const PlanPtr& root) { return root; }
PlanPtr fold_constants(const PlanPtr& root) { return root; }

PlanPtr optimize(const PlanPtr& root) {
    auto p = fold_constants(root);
    p = pushdown_selection(p);
    p = pushdown_projection(p);
    return p;
}

}
