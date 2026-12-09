#pragma once

#include "mst/algorithms/disjoint_set_union.hpp"
#include "mst/model/MinimumSpanningTree.hpp"

#include <functional>
#include <variant>

namespace mst {

enum class Algorithm { prim, kruskal };
enum class Decision { accepted, already_included, cycle };

template <typename W> struct TraceStep {
    Edge<W> edge;
    Decision decision;
    std::optional<typename WeightTraits<W>::Sum> subtotal;
    std::size_t accepted;
};

template <typename W> struct PrimStep {
    TraceStep<W> common;
    std::size_t included_vertices;
};

template <typename W> struct KruskalStep {
    TraceStep<W> common;
    std::size_t components;
};

template <typename W> using TraceEvent = std::variant<PrimStep<W>, KruskalStep<W>>;

template <typename W> struct BuildOptions {
    VertexId start{};
    std::pmr::memory_resource* scratch = std::pmr::get_default_resource();
    // Must outlive the resulting tree.
    std::pmr::memory_resource* storage = std::pmr::get_default_resource();
    std::function<void(const TraceEvent<W>&)> trace{};
};

namespace detail {

template <typename W> class TraceProgress {
  public:
    [[nodiscard]] TraceStep<W> step(Edge<W> edge, Decision decision, std::size_t accepted) {
        if constexpr (std::is_integral_v<W>) {
            if (decision == Decision::accepted) {
                total_.add(edge.weight);
            }
            return {edge, decision, total_.narrow(), accepted};
        } else {
            if (representable_ && decision == Decision::accepted) {
                representable_ = total_.add(edge.weight).has_value();
            }
            using Sum = WeightTraits<W>::Sum;
            return {edge, decision, representable_ ? std::optional<Sum>{total_.value()} : std::nullopt,
                    accepted};
        }
    }

  private:
    std::conditional_t<std::is_integral_v<W>, ExactIntegerSum, WeightAccumulator<W>> total_;
    bool representable_{true};
};

} // namespace detail
} // namespace mst
