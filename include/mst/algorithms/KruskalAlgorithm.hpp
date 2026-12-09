#pragma once

#include "mst/algorithms/MstAlgorithm.hpp"

namespace mst {

template <typename W> struct KruskalAlgorithm {
    [[nodiscard]] static Result<SpanningTree<W>> build(const Graph<W>& graph,
                                                       const BuildOptions<W>& options = {}) {
        const auto vertices = graph.vertex_count();
        if (vertices == 0) {
            return fail(ErrorCode::invalid_vertex_count, "the graph has no vertices");
        }
        const auto required = vertices - 1;
        DisjointSetUnion sets{vertices, options.scratch};
        std::pmr::vector<EdgeId> order(graph.edges().size(), options.scratch);
        for (std::size_t i = 0; i < order.size(); ++i) {
            order[i] = EdgeId{i};
        }
        std::sort(order.begin(), order.end(), [&](EdgeId left, EdgeId right) {
            return graph.edge(left).key() < graph.edge(right).key();
        });
        std::pmr::vector<EdgeId> accepted{options.scratch};
        accepted.reserve(required);
        detail::TraceProgress<W> progress;

        for (const auto id : order) {
            const auto& edge = graph.edge(id);
            const auto joined = sets.unite(edge.u, edge.v);
            if (joined) {
                accepted.push_back(id);
            }
            if (options.trace) {
                options.trace(KruskalStep<W>{
                    progress.step(edge, joined ? Decision::accepted : Decision::cycle, accepted.size()),
                    sets.component_count()});
            }
            if (accepted.size() == required) {
                break;
            }
        }
        return SpanningTree<W>::complete(graph, accepted, options.scratch, options.storage);
    }
};

} // namespace mst
