#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>

#include "network.hpp"

Vec<std::string> split_tokens(const std::string& text) {
    Vec<std::string> out;
    std::istringstream stream(text);
    std::string piece;
    while (stream >> piece) {
        out.append(piece);
    }
    return out;
}

int main() {
    std::string line;
    std::getline(std::cin, line);
    auto names = split_tokens(line);

    Network net(names.count());
    for (std::size_t i = 0; i < names.count(); ++i)
        net.set_label(i, names[i]);

    std::string body;
    for (std::size_t i = 0; i < net.vertex_count(); ++i) {
        std::string row;
        std::getline(std::cin, row);
        body += row + " ";
    }
    auto cells = split_tokens(body);

    const std::size_t n = net.vertex_count();
    if (cells.count() != n * n)
        throw std::invalid_argument("Error: invalid input");

    // проверка симметрии
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = i + 1; j < n; ++j)
            if (cells[i * n + j] != cells[j * n + i])
                throw std::invalid_argument("Error: invalid matrix");

    // проверка весов
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            const std::string& cell = cells[i * n + j];
            for (char c : cell)
                if (!std::isdigit(static_cast<unsigned char>(c)))
                    throw std::invalid_argument("Error: invalid weight: " + cell);
            if (std::stoi(cell) > 1023)
                throw std::invalid_argument("Error: invalid weight: " + cell);
        }
    }

    if (!connected(cells, n))
        throw std::invalid_argument("Error: graph is disconnected");

    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = i + 1; j < n; ++j)
            net.link(i, j, static_cast<std::size_t>(std::stoi(cells[i * n + j])));

    auto links = net.collect_links();
    sort_by_cost(links);
    auto tree = mst(links, n);
    sort_by_labels(tree, net);

    // вывод имён
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << net.labels()[i];
        std::cout << (i + 1 == n ? '\n' : ' ');
    }

    // вывод матрицы
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            std::cout << net.matrix()[i][j];
            std::cout << (j + 1 == n ? '\n' : ' ');
        }
    }
    std::cout << '\n';

    // вывод рёбер MST и суммы
    std::size_t total = 0;
    for (std::size_t i = 0; i < tree.count(); ++i) {
        std::cout << net.labels()[tree[i].ends.first]
                  << ' '
                  << net.labels()[tree[i].ends.second]
                  << '\n';
        total += tree[i].cost;
    }
    std::cout << total;

    return 0;
}