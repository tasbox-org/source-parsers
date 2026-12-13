#pragma once

#include "../structs/geometry.hpp"
#include "bspparser/bsp.hpp"

namespace BspParser::Accessors {
  /**
   * Walks the node tree until a leaf containing the given world-space position is found.
   * @remarks If the point is outside the map, the leaf down the right-most branch of the binary tree will be returned.
   */
  [[nodiscard]] const Structs::Leaf& getLeafAtPoint(const Bsp& bsp, int32_t nodeIndex, const Structs::Vector& point);
}
