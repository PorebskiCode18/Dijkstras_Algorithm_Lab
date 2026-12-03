#include "shortest.hpp"
#include <queue>
#include <limits>
#include <functional>
using namespace std;

long long dijkstra(
    const unordered_map<int, vector<pair<int, int>>>& graph,
    int start,
    int end
){
    unordered_map<int, long long> distances;
    for (const auto& [node, neighbors] : graph){
        distances[node] = numeric_limits<long long>::max();
    }
    distances[start] = 0;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({0, start});
    while (!pq.empty()){
        auto [currentDistance,currentNode] =pq.top();
        pq.pop();
        if (currentDistance != distances[currentNode]){
            continue;
        }
        if (currentNode == end){
            return currentDistance;
        }
        auto it = graph.find(currentNode);
        if (it == graph.end()){
            continue;
        }
        for (const auto& [neighbor, weight] : it->second){
            if (weight < 0){
                return -1;
            }
            long long newDistance = currentDistance + weight;
            if (newDistance < distances[neighbor]){
                distances[neighbor] = newDistance;
                pq.push({newDistance, neighbor});
            }    
        }    
    }
    return -1;
};
