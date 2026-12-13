#pragma once

#include <span>

#include "../structs/geometry.hpp"

namespace BspParser::Internal {
  /**
   * https://github.com/ValveSoftware/source-sdk-2013/blob/80092f45d567dd680e798f1f9245e719f5fe2155/src/utils/vbsp/brushbsp.cpp#L418
   */
  [[nodiscard]] const Structs::Node* getNodeAtPoint(
    const Structs::Node* headNode,
    const Structs::Vector& point,
    std::span<Structs::Plane> planes,
    std::span<Structs::Node> nodes
  );
}
