
#include <iostream>
#include "src/shortest.hpp"

using namespace std;

int main() {
    unordered_map<int, vector<pair<int, int>>> graph = {
        {0, {{1, 4}, {2, 1}}},
        {1, {{3, 1}}},
        {2, {{1, 2}, {3, 5}}},
        {3, {{4, 3}}},
        {4, {}}
    };

    cout << "Shortest path from 0 to 4: "
         << dijkstra(graph, 0, 4) << endl;
    cout << "Shortest path from 0 to 3: "
         << dijkstra(graph, 0, 3) << endl;
    cout << "Shortest path from 4 to 0: "
         << dijkstra(graph, 4, 0) << endl;
    cout << "Shortest path from 2 to 2: "
         << dijkstra(graph, 2, 2) << endl;

    return 0;
}
