#pragma once

#include <unordered_map>
#include <vector>
#include <utility>

long long dijkstra(
    const std::unordered_map<int, std::vector<std::pair<int, int>>>& graph,
    int start,
    int end
);
