#pragma once

#include "mst/algorithms/KruskalAlgorithm.hpp"
#include "mst/algorithms/PrimAlgorithm.hpp"

namespace mst {

template <typename W>
[[nodiscard]] Result<SpanningTree<W>> build_mst(Algorithm algorithm, const Graph<W>& graph,
                                                const BuildOptions<W>& options = {}) {
    switch (algorithm) {
    case Algorithm::prim:
        return PrimAlgorithm<W>::build(graph, options);
    case Algorithm::kruskal:
        return KruskalAlgorithm<W>::build(graph, options);
    }
    return fail(ErrorCode::invalid_option, "unknown algorithm");
}

} // namespace mst
