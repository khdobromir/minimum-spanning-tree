# Минимальное остовное дерево

C++-библиотека строит минимальное остовное дерево простого взвешенного неориентированного графа алгоритмами Прима и Крускала. Она восстанавливает путь по дереву, проверяет минимальность, генерирует графы и записывает замеры времени и памяти в CSV. Для несвязного графа оба алгоритма возвращают ошибку `disconnected`.

## Сборка

Для сборки нужны CMake 3.30 или новее, Ninja и компилятор со стандартной библиотекой C++23. Внешних зависимостей нет.

```bash
cmake --preset release
cmake --build --preset release
```

Чтобы подключить проект к своему приложению через CMake, добавьте его каталог с помощью `add_subdirectory` и свяжите цель приложения с `mst_core`. Для замеров используйте `mst_benchmark`, который подключает `mst_core` автоматически.

## Использование

Программа ниже читает граф, строит остов и выводит его вес и путь от первой до шестой вершины.

```cpp
#include "mst/algorithms/strategies.hpp"
#include "mst/io/GraphFileReader.hpp"
#include "mst/path/TreePathFinder.hpp"

#include <iostream>

int main() {
    using namespace mst;

    const auto graph = GraphReader<std::int64_t>::read("examples/chapter1.txt");
    if (!graph) {
        std::cerr << describe(graph.error()) << '\n';
        return 1;
    }

    const auto tree = build_mst(Algorithm::prim, *graph);
    if (!tree) {
        std::cerr << describe(tree.error()) << '\n';
        return 1;
    }

    const auto path = PathFinder<std::int64_t>::find(*tree, VertexId{0}, VertexId{5});
    if (!path) {
        std::cerr << describe(path.error()) << '\n';
        return 1;
    }

    std::cout << "Вес остова: " << tree->weight() << '\n';
    for (const auto vertex : path->vertices) {
        std::cout << vertex.index() + 1 << ' ';
    }
    std::cout << "\nВес пути: " << path->weight << '\n';
}
```

На графе из курсовой вес остова равен 11. Путь `1 → 3 → 2 → 4 → 5 → 6` тоже весит 11. Для Крускала передайте `Algorithm::kruskal`. Начальную вершину Прима можно передать в `BuildOptions::start`. Номера вершин в C++ начинаются с нуля.

Для проверки остова используйте `MstValidator<W>::validate`, для генерации графа — `GraphGenerator<W>::generate`, для записи — `GraphWriter<W>::write`. Значение `W` может быть `std::int64_t` или `double`.

## Формат графа

Первая строка содержит число вершин `n` и число рёбер `m`. За ней следуют ровно `m` строк вида `u v weight`. Вершины в файле нумеруются от 1 до `n`. Петли и повторные пары запрещены. После последней записи допустимы пробельные строки.

```text
3 3
1 2 -4
2 3 0
1 3 7
```

Для вещественных весов подходит `GraphReader<double>`. Допустима также запись с экспонентой. Ошибки чтения содержат код и описание, а для ошибочных полей файла — строку и столбец.

- [Архитектура](docs/architecture.md)
- [Алгоритмы](docs/algorithms.md)
- [Замеры и экспорт CSV](docs/experiments.md)
