#include "leaf-accessors.hpp"

#include "../helpers/vector-maths.hpp"

namespace BspParser::Accessors {
  namespace {
    constexpr float testEpsilon = 0.1;

    // https://github.com/ValveSoftware/source-sdk-2013/blob/master/src/utils/vrad/vismat.cpp#L95
    const Structs::Leaf& getLeafAtPoint(const Bsp& bsp, const int32_t nodeIndex, const Structs::Vector& point) {
      if (nodeIndex < 0) {
        return bsp.leaves[-1 - nodeIndex];
      }

      const auto& node = bsp.nodes[nodeIndex];
      const auto& plane = bsp.planes[node.planeNum];

      const auto distance = Internal::dot(point, plane.normal) - plane.distance;

      if (distance > testEpsilon) {
        return getLeafAtPoint(bsp, node.children[0], point);
      }

      if (distance < -testEpsilon) {
        return getLeafAtPoint(bsp, node.children[1], point);
      }

      const auto& testLeaf = getLeafAtPoint(bsp, node.children[0], point);
      if (testLeaf.cluster != -1) {
        return testLeaf;
      }

      return getLeafAtPoint(bsp, node.children[1], point);
    }
  }

  const Structs::Leaf& getLeafAtPoint(const Bsp& bsp, const Structs::Vector& point) {
    return getLeafAtPoint(bsp, 0, point);
  }
}
