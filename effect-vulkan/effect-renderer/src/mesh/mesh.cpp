#include "mesh.h"
#include "types.h"
#include "vertex.h"

using namespace effect;

size_t Mesh::get_index_buffer_size() const {
    return indices.size() * sizeof(Index);
}

size_t Mesh::get_vertex_buffer_size() const {
    return vertices.size() * sizeof(Vertex);
}

const Index *Mesh::get_index_data() const { return indices.data(); }

const Vertex *Mesh::get_vertex_data() const { return vertices.data(); }
