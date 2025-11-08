#include "explain.hpp"
#include <sstream>

namespace minisqlpp {

static void dump(const PlanPtr& n, std::ostringstream& oss, int depth) {
    if (!n) return;
    for (int i = 0; i < depth; ++i) oss << "  ";
    switch (n->kind) {
        case NodeKind::Scan:
            oss << "Scan(" << n->table << ")\n"; break;
        case NodeKind::Filter:
            oss << "Filter(...)\n"; break;
        case NodeKind::Project:
            oss << "Project(...)\n"; break;
    }
    for (auto& c : n->children) dump(c, oss, depth+1);
}

std::string explain(const PlanPtr& plan) {
    std::ostringstream oss;
    dump(plan, oss, 0);
    return oss.str();
}

}
