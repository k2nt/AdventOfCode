#include <cmath>
#include <cstdint>
#include <format>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_set>
#include <unordered_map>

using Edges = 
    std::unordered_map<
        std::uint32_t,
        std::unordered_set<std::uint32_t>>;

std::unordered_map<std::uint32_t, std::uint32_t> getDistanceFromStartingIndex(
    const Edges& edges,
    std::uint32_t start)
{
    std::unordered_map<std::uint32_t, std::uint32_t> dist;
    dist[start] = 0;

    std::queue<std::uint32_t> q;
    q.push(start);

    while (!q.empty())
    {
        std::uint32_t u = q.front();
        q.pop();

        for (auto v : edges.at(u))
        {
            if (!dist.contains(v))
            {
                q.push(v);
                dist[v] = dist[u] + 1;
            }
        }
    }

    return dist;
}

std::uint32_t FindCentroidIndexBfs(const Edges& edges)
{
    auto numNodes = edges.size();
    auto length = static_cast<std::uint32_t>(sqrt(numNodes));

    if (length * length != numNodes || length % 2 == 0)
    {
        throw std::runtime_error("expected an odd-sized square graph");
    }

    std::optional<std::uint32_t> corner1 = std::nullopt;
    for (const auto& [u, neighbors] : edges)
    {
        if (neighbors.size() == 2)
        {
            corner1 = u;
            break;
        }
    }

    if (!corner1.has_value())
    {
        throw std::runtime_error("corner1 not found");
    }

    auto distCorner1 = getDistanceFromStartingIndex(edges, corner1.value());

    std::optional<std::uint32_t> corner2 = std::nullopt;

    for (auto u : std::views::keys(distCorner1))
    {
        if (edges.at(u).size() == 2 && u != corner1 && distCorner1.at(u) == length - 1)
        {
            corner2 = u;
            break;
        }
    }

    if (!corner2.has_value())
    {
        throw std::runtime_error("corner2 not found");
    }

    auto distCorner2 = getDistanceFromStartingIndex(edges, corner2.value());

    for (auto u : std::views::keys(distCorner1))
    {
        if (distCorner1.at(u) == length - 1 && distCorner2.at(u) == length - 1)
        {
            return u;
        }
    }

    throw std::runtime_error("no centroid found");
}

std::uint32_t FindCentroidIndexDiagonalWalk(const Edges& edges)
{
    auto numNodes = edges.size();
    auto length = static_cast<std::uint32_t>(std::sqrt(numNodes));

    if (length * length != numNodes || length % 2 == 0)
    {
        throw std::runtime_error("expected an odd-sized square graph");
    }

    std::optional<std::uint32_t> corner = std::nullopt;
    for (const auto& [u, neighbors] : edges)
    {
        if (neighbors.size() == 2)
        {
            corner = u;
            break;
        }
    }

    if (!corner.has_value())
    {
        throw std::runtime_error("corner not found");
    }

    std::unordered_set<std::uint32_t> seen;
    seen.insert(corner.value());

    auto u = corner.value();
    std::uint32_t curStep = 0;

    while (curStep++ < length / 2)
    {
        std::vector<std::uint32_t> neighbors;
        for (auto v : edges.at(u))
        {
            if (!seen.contains(v))
            {
                neighbors.push_back(v);
            }
        }

        if (neighbors.size() != 2)
        {
            throw std::runtime_error("expected two forward neighbors");
        }

        std::optional<std::uint32_t> nextU = std::nullopt;

        for (auto v : edges.at(neighbors[0]))
        {
            if (v != u && edges.at(neighbors[1]).contains(v))
            {
                nextU = v;
                break;
            }
        }

        if (!nextU.has_value())
        {
            throw std::runtime_error("cannot find next u");
        }

        seen.insert(neighbors[0]);
        seen.insert(neighbors[1]);
        u = nextU.value();
        seen.insert(u);
    }

    return u;
}

int main()
{
    Edges edges;

    std::string line;

    while (std::getline(std::cin, line))
    {
        std::istringstream row(line);
        
        std::uint32_t u;
        char sep;

        row >> u;

        std::uint32_t v;
        while (row >> sep >> v)
        {
            edges[u].insert(v);
            edges[v].insert(u);
        }
    }

    std::cout << std::format("6A BFS O(N): {}", FindCentroidIndexBfs(edges)) << "\n";
    std::cout << std::format("6A Diagonal Walk O(sqrt(N)): {}", FindCentroidIndexDiagonalWalk(edges)) << "\n";
}
