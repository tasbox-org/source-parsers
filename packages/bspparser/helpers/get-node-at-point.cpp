#include "get-node-at-point.hpp"

#include "vector-maths.hpp"

namespace BspParser::Internal {
  const Structs::Node* getNodeAtPoint(
    const Structs::Node* headNode,
    const Structs::Vector& point,
    const std::span<Structs::Plane> planes,
    const std::span<Structs::Node> nodes
  ) {
    while (headNode->planeNum >= 0 && headNode->planeNum < planes.size()) {
      float d;
      const Structs::Plane* const plane = &planes[headNode->planeNum];

      switch (plane->type) {
        case 0:
          d = point.x;
          break;
        case 1:
          d = point.y;
          break;
        case 2:
          d = point.z;
          break;
        default:
          d = dot(point, plane->normal);
          break;
      }

      d -= plane->distance;
      headNode = &nodes[headNode->children[d >= 0 ? 0 : 1]];
    }

    return headNode;
  }
}
