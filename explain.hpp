#pragma once
#include <string>
#include "ir.hpp"

namespace minisqlpp {

std::string explain(const PlanPtr& plan);

}
