#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (containsVertex(vertex)) {
        return false;
    }

    adjacency_[vertex] = {};
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    if (containsEdge(from, to)) {
        return false;
    }

    adjacency_[from].push_back(to);
    weights_[{from, to}] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }
    adjacency_.erase(vertex);
    for (auto& [v, neighbors] : adjacency_) {
        neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), vertex), neighbors.end());
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsEdge(from, to)) {
        return false;
    }
    auto& neighbors = adjacency_[from];
    neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), to), neighbors.end());
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from)) {
        return false;
    }
    const auto& neighbors = adjacency_.at(from);
    return std::find(neighbors.begin(), neighbors.end(), to) != neighbors.end();
}
    

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return {};
    }
    return adjacency_.at(vertex);
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (!containsEdge(from, to)) {
        throw std::invalid_argument("Edge does not exist");
    }
    return weights_.at({from, to});
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> queue;

    visited.insert(start);
    queue.push(start);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();
        result.push_back(current);

        for (const auto& neighbor : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                queue.push(neighbor);
            }
        }
    }

    return result;
}

//depth first search implementation
std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;

    std::stack<Vertex> stack;
    stack.push(start);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();

        if (visited.find(current) == visited.end()) {
            visited.insert(current);
            result.push_back(current);

            for (const auto& neighbor : adjacency_.at(current)) {
                if (visited.find(neighbor) == visited.end()) {
                    stack.push(neighbor);
                }
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    std::unordered_set<Vertex> visited;
    std::stack<Vertex> stack;
    stack.push(from);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();

        if (current == to) {
            return true;
        }

        if (visited.find(current) == visited.end()) {
            visited.insert(current);

            for (const auto& neighbor : adjacency_.at(current)) {
                if (visited.find(neighbor) == visited.end()) {
                    stack.push(neighbor);
                }
            }
        }
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    std::unordered_map<Vertex, Vertex> previous;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> queue;

    visited.insert(from);
    queue.push(from);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();

        if (current == to) {
            break;
        }

        for (const auto& neighbor : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                previous[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }

    std::vector<Vertex> path;
    for (Vertex at = to; at != from; at = previous[at]) {
        if (previous.find(at) == previous.end()) {
            return {}; // No path found
        }
        path.push_back(at);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}
