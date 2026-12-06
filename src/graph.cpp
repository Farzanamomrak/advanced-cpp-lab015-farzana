#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>
#include <limits>
#include <functional>

Graph::Graph() = default;

bool Graph::empty() const noexcept
{
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept
{
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept
{
    std::size_t count = 0;
    for (const auto &[vertex, neighbors] : adjacency_)
    {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex &vertex)
{
    auto result = adjacency_.emplace(vertex, std::vector<Vertex>{});
    return result.second;
}

bool Graph::addEdge(const Vertex &from, const Vertex &to, int weight)
{
    if (weight < 0)
    {
        throw std::invalid_argument("edge weight must be a non-negative integer");
    }
    addVertex(from);
    addVertex(to);

    if (containsEdge(from, to))
    {
        return false;
    }
    adjacency_[from].push_back(to);
    weights_[{from, to}] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex &vertex)
{
    if (!containsVertex(vertex))
    {
        return false;
    }
    adjacency_.erase(vertex);
    for (auto &[from, neighbors] : adjacency_)
    {
        neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), vertex), neighbors.end());
        weights_.erase({from, vertex});
    }
    for (auto it = weights_.begin(); it != weights_.end();)
    {
        if (it->first.first == vertex)
        {
            it = weights_.erase(it);
        }
        else
        {
            ++it;
        }
    }
    return true;
}

bool Graph::removeEdge(const Vertex &from, const Vertex &to)
{
    if (!containsEdge(from, to))
    {
        return false;
    }
    auto &neighbors = adjacency_[from];
    neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), to), neighbors.end());
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex &vertex) const
{
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from))
    {
        return false;
    }
    const auto &neighbors = adjacency_.at(from);
    return std::find(neighbors.begin(), neighbors.end(), to) != neighbors.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex &vertex) const
{
    if (!containsVertex(vertex))
    {
        throw std::out_of_range("Vertex not found");
    }
    return adjacency_.at(vertex);
}

int Graph::weight(const Vertex &from, const Vertex &to) const
{
    if (!containsEdge(from, to))
    {
        throw std::out_of_range("Edge not found");
    }
    return weights_.at({from, to});
}

std::vector<Graph::Vertex> Graph::vertices() const
{
    std::vector<Vertex> result;
    for (const auto &[vertex, _] : adjacency_)
    {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const
{
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto &[from, neighbors] : adjacency_)
    {
        for (const auto &to : neighbors)
        {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex &start) const
{
    std::vector<Vertex> result;
    if (!containsVertex(start))
    {
        throw std::out_of_range("Vertex not found");
    }
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    q.push(start);
    visited.insert(start);
    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();
        result.push_back(current);
        for (const auto &neighbor : adjacency_.at(current))
        {
            if (visited.insert(neighbor).second)
            {
                q.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex &start) const
{
    std::vector<Vertex> result;

    if (!containsVertex(start))
    {
        return result;
    }

    std::stack<Vertex> s;
    std::unordered_set<Vertex> visited;

    s.push(start);

    while (!s.empty())
    {
        Vertex current = s.top();
        s.pop();

        if (visited.find(current) != visited.end())
        {
            continue;
        }

        visited.insert(current);
        result.push_back(current);

        for (const auto &neighbor : adjacency_.at(current))
        {
            if (visited.find(neighbor) == visited.end())
            {
                s.push(neighbor);
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from) || !containsVertex(to))
    {
        return false;
    }
    if (from == to)
    {
        return true;
    }
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    q.push(from);
    visited.insert(from);
    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();
        for (const auto &neighbor : adjacency_.at(current))
        {
            if (neighbor == to)
            {
                return true;
            }
            if (visited.insert(neighbor).second)
            {
                q.push(neighbor);
            }
        }
    }
    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from) || !containsVertex(to))
    {
        return {};
    }
    if (from == to)
    {
        return {from};
    }
    using Distance = long long;
    const Distance INF = std::numeric_limits<Distance>::max();

    std::unordered_map<Vertex, Distance> distances;
    std::unordered_map<Vertex, Vertex> previous;

    for (const auto &vertex : vertices())
    {
        distances[vertex] = INF;
    }

    using Entry = std::pair<Distance, Vertex>;

    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
    distances[from] = 0;
    pq.push({0, from});

    while (!pq.empty())
    {
        auto [current_distance, current] = pq.top();
        pq.pop();

        if (current == to)
        {
            break;
        }

        if (current_distance > distances[current])
        {
            continue;
        }

        for (const auto &neighbor : adjacency_.at(current))
        {
            Distance new_distance = current_distance + weights_.at({current, neighbor}); // Assuming unit edge weights
            if (new_distance < distances[neighbor])
            {
                distances[neighbor] = new_distance;
                previous[neighbor] = current;
                pq.push({new_distance, neighbor});
            }
        }
    }

    if (distances[to] == INF)
    {
        return {};
    }

    std::vector<Vertex> path;
    Vertex current = to;
    while (current != from)
    {
        path.push_back(current);
        current = previous.at(current);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}
