#include "get-leaf.hpp"

#include "vector-maths.hpp"

namespace BspParser::Internal {
  namespace {
    constexpr float testEpsilon = 0.1;
  }

  const Structs::Leaf& getLeafAtPoint(
    const int32_t nodeIndex,
    const Structs::Vector& point,
    const std::span<Structs::Plane> planes,
    const std::span<Structs::Node> nodes,
    const std::span<Structs::Leaf> leaves
  ) {
    if (nodeIndex < 0) {
      return leaves[-1 - nodeIndex];
    }

    const auto& node = nodes[nodeIndex];
    const auto& plane = planes[node.planeNum];

    const auto distance = dot(point, plane.normal) - plane.distance;

    if (distance > testEpsilon) {
      return getLeafAtPoint(node.children[0], point, planes, nodes, leaves);
    }

    if (distance < -testEpsilon) {
      return getLeafAtPoint(node.children[1], point, planes, nodes, leaves);
    }

    const auto& testLeaf = getLeafAtPoint(node.children[0], point, planes, nodes, leaves);
    if (testLeaf.cluster != -1) {
      return testLeaf;
    }

    return getLeafAtPoint(node.children[1], point, planes, nodes, leaves);
  }
}
