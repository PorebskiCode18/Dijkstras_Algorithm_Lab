#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/shortest.hpp"

#include <unordered_map>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;



// Generate a random directed graph.
unordered_map<int, vector<pair<int, int>>> generateGraph(int nodes, double density, mt19937& rng) {
    unordered_map<int, vector<pair<int, int>>> graph;

    for (int i = 0; i < nodes; i++) {
        graph[i] = {};
    }
    uniform_int_distribution<int> weightDist(1, 20);
    // Ensure there is a path from node 0 to the last node.
    for (int i = 0; i < nodes - 1; i++) {
        graph[i].push_back({i + 1, weightDist(rng)});
    }

    uniform_int_distribution<int> nodeDist(0, nodes - 1);

    int maxEdges = nodes * (nodes - 1);
    int targetEdges = max(nodes - 1,static_cast<int>(maxEdges * density));

    // Add random edges without duplicates.
    vector<vector<bool>> used(nodes, vector<bool>(nodes, false));

    for (int i = 0; i < nodes - 1; i++) {
        used[i][i + 1] = true;
    }

    int currentEdges = nodes - 1;

    while (currentEdges < targetEdges) {
        int u = nodeDist(rng);
        int v = nodeDist(rng);

        if (u == v || used[u][v]) {
            continue;
        }

        used[u][v] = true;
        graph[u].push_back({v, weightDist(rng)});
        currentEdges++;
    }

    return graph;
}

TEST_CASE("Benchmark Dijkstra by graph size and density") {
    mt19937 rng(42);

    vector<int> nodeCounts = {
        100, 250, 500, 750, 1000, 1500, 2000
    };

    vector<double> densities = {
        0.02, 0.10, 0.50
    };

    for (double density : densities) {
        for (int nodes : nodeCounts) {
            unordered_map<int, vector<pair<int, int>>> graph = generateGraph(nodes, density, rng);

            string benchmarkName = "Dijkstra - " + to_string(nodes) + " nodes, " + to_string(density * 100) + "% density";

            BENCHMARK(benchmarkName.c_str()) {
                return dijkstra(graph, 0, nodes - 1);
            };
        }
    }
}
