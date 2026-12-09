# Архитектура

`GraphBuilder<W>` проверяет размеры и рёбра, нормализует порядок концов и хранит множество уже добавленных пар. Обе перегрузки `add_edge` проходят через одну проверку. `GraphReader<W>` добавляет диагностику файла и строки, а `GraphWriter<W>` сохраняет номера от единицы и обратимо записывает вещественные веса.

`Graph<W>` владеет одним массивом рёбер и CSR-индексом из смещений и двух записей `EdgeId` на ребро. Методы, возвращающие `std::span<const T>` или ссылку, имеют lvalue-квалификатор. Представление действительно, пока владелец и его данные остаются на месте. `VertexId` и `EdgeId` содержат разные типы тегов, нумеруются с нуля и не преобразуются друг в друга.

Функция `build_mst` вызывает `PrimAlgorithm<W>::build` или `KruskalAlgorithm<W>::build` по значению `Algorithm`. Алгоритм читает граф через константную ссылку. Очередь, DSU и выборка рёбер принадлежат одному вызову. `WeightTraits` задаёт тип суммы и правила сравнения для `std::int64_t` и `double`.

`SpanningTree<W>` создаётся после принятия `n − 1` рёбер. Оно владеет копиями выбранных рёбер в порядке принятия и собственным CSR-индексом. `PathFinder<W>` выполняет итеративный DFS, `PathResult<W>` владеет найденным маршрутом. `MstValidator<W>` принимает готовое дерево или независимо сформированного кандидата, поэтому его можно проверить заведомо ошибочными данными.

Граф и дерево хранит вызывающий код. `BenchmarkRunner` загружает граф из файла или получает черновик от `GraphGenerator<W>`. Подготовка CSR измеряется отдельно.

```mermaid
classDiagram
    class GraphW["Graph<W>"]
    class EdgeW["Edge<W>"]
    class GraphBuilderW["GraphBuilder<W>"]
    class GraphReaderW["GraphReader<W>"]
    class GraphWriterW["GraphWriter<W>"]
    class SpanningTreeW["SpanningTree<W>"]
    class PathResultW["PathResult<W>"]
    class PathFinderW["PathFinder<W>"]
    class ValidatorW["MstValidator<W>"]
    class GeneratorW["GraphGenerator<W>"]
    class PrimW["PrimAlgorithm<W>"]
    class KruskalW["KruskalAlgorithm<W>"]
    EdgeW *-- VertexId
    GraphW *-- EdgeW
    GraphW *-- CsrIndex
    CsrIndex *-- EdgeId
    GraphBuilderW ..> GraphW : finish
    GraphReaderW ..> GraphBuilderW
    GraphWriterW ..> GraphW
    PrimW ..> GraphW
    KruskalW ..> GraphW
    PrimW ..> SpanningTreeW : build
    KruskalW ..> SpanningTreeW : build
    KruskalW ..> DisjointSetUnion
    SpanningTreeW *-- GraphW
    PathFinderW ..> SpanningTreeW
    PathFinderW ..> PathResultW
    ValidatorW ..> GraphW
    ValidatorW ..> SpanningTreeW
    GeneratorW ..> GraphBuilderW
    BenchmarkRunner ..> GeneratorW
    BenchmarkRunner ..> TrackingMemoryResource
```

## Владение ресурсами

Рабочие PMR-контейнеры ссылаются на `BuildOptions::scratch`. Контейнеры результата ссылаются на `BuildOptions::storage`, который должен существовать до уничтожения дерева. Аналогичное правило действует для ресурса, переданного в `GraphBuilder::finish`. Ресурсы по умолчанию предоставляет стандартная библиотека. При копировании контейнеры выделяются из ресурса по умолчанию, а перемещение сохраняет исходный ресурс. Присваивание графа отключено, чтобы создание новой версии было явным и комплект рёбер с индексом менялся целиком.

`BuildOptions` хранит обработчик трассировки в `std::function`. Алгоритм вызывает его синхронно при построении. Событие передаётся как вариант `PrimStep<W>` или `KruskalStep<W>`. Функции возвращают ожидаемые ошибки через `Result<T>`, псевдоним `std::expected<T, Error>`. Функция `describe` формирует сообщение с кодом, описанием и позицией в файле, если она известна.
