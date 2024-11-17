#ifndef EFFECT_MESH_MESH_H
#define EFFECT_MESH_MESH_H

#include "types.h"
#include "vertex.h"
#include <cstddef>
#include <vector>

namespace effect {
class Mesh {
  private:
    std::vector<Index> indices;
    std::vector<Vertex> vertices;

  public:
    Mesh(std::vector<Index> indices, std::vector<Vertex> vertices)
        : vertices{vertices}, indices{indices} {};

    size_t get_index_buffer_size() const;
    size_t get_vertex_buffer_size() const;
    const Index *get_index_data() const;
    const Vertex *get_vertex_data() const;
};
} // namespace effect

#endif
