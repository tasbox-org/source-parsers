#pragma once

#include <span>

#include "../structs/geometry.hpp"

namespace BspParser::Internal {
  /**
   * https://github.com/ValveSoftware/source-sdk-2013/blob/master/src/utils/vrad/vismat.cpp#L95
   */
  [[nodiscard]] const Structs::Leaf& getLeafAtPoint(
    int32_t nodeIndex,
    const Structs::Vector& point,
    std::span<Structs::Plane> planes,
    std::span<Structs::Node> nodes,
    std::span<Structs::Leaf> leaves
  );
}
