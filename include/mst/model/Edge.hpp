#pragma once

#include "mst/core/weight.hpp"

#include <cassert>
#include <compare>
#include <tuple>

namespace mst {

template <typename Tag> class Identifier {
  public:
    constexpr Identifier() = default;
    explicit constexpr Identifier(std::size_t index) : index_{index} {}
    [[nodiscard]] constexpr std::size_t index() const { return index_; }
    constexpr auto operator<=>(const Identifier&) const = default;

  private:
    std::size_t index_{};
};

using VertexId = Identifier<struct VertexTag>;
using EdgeId = Identifier<struct EdgeTag>;

template <typename W> struct Edge {
    static_assert(std::is_same_v<W, std::int64_t> || std::is_same_v<W, double>,
                  "only int64 and double weights are supported");

    VertexId u;
    VertexId v;
    W weight;

    [[nodiscard]] constexpr auto key() const { return std::tuple{weight, u, v}; }
    [[nodiscard]] constexpr VertexId other(VertexId endpoint) const {
        assert(u != v);
        assert(endpoint == u || endpoint == v);
        return endpoint == u ? v : u;
    }

    constexpr bool operator==(const Edge&) const = default;
};

[[nodiscard]] constexpr std::size_t simple_edge_limit(std::size_t vertices) {
    if (vertices < 2) {
        return 0;
    }
    auto first = vertices;
    auto second = vertices - 1;
    if (first % 2 == 0) {
        first /= 2;
    } else {
        second /= 2;
    }
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    return first > max / second ? max : first * second;
}

inline constexpr std::size_t default_memory_limit = 512U * 1024U * 1024U;

[[nodiscard]] constexpr bool fits_memory_estimate(std::size_t vertices, std::size_t edges, std::size_t limit,
                                                  std::size_t per_vertex, std::size_t per_edge) {
    return vertices <= limit / per_vertex && edges <= (limit - vertices * per_vertex) / per_edge;
}

} // namespace mst
