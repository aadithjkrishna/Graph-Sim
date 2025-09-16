#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <queue>
#include <unordered_set>

#include "Colors.hpp"

struct int2 {
    int x;
    int y;
};

struct GPUPoints {
    glm::vec4 coords;
    glm::vec4 color = Colors::WHITE;
};

struct GPUEdges {
    int2 connections;
};

struct GraphNode {
    glm::vec2 position;               // For drawing
    char name;
    std::vector<int> neighbors;
    bool visited = false;             // For traversal
};

struct Graph {
    std::vector<GraphNode> nodes;
    std::vector <GPUPoints> points;

    void addNode(glm::vec2 position, char name) {
        nodes.push_back({ position, name});
        updateVertices(position);
    }

    void addNode(glm::vec2 position) {
        nodes.push_back({ position });
        updateVertices(position);
    }

    void addEdge(int from, int to, bool bidirectional = false) {
        if (from >= nodes.size() || to >= nodes.size()) return;
        nodes[from].neighbors.push_back(to);
        if (bidirectional) {
            nodes[to].neighbors.push_back(from);
        }
    }

    void clear() {
        nodes.clear();
    }

    int isNode(glm::vec2 position) {
        for (int i = 0; i < nodes.size(); i++) {
            if (nodes[i].position == position) {
                return i;
            }
        }
        return -1;
    }

    void updateVertices(glm::vec2 position) {
        points.push_back({ .coords = {position, 0, 0} });
    }

    void printGraph() {
        for (auto &node : nodes) {
            std::cout << "Node -> " << node.name << " Position: " << node.position.x << ", " << node.position.y << '\n';
            for (auto& neighbour : node.neighbors) {
                std::cout << "Neighbour -> " << nodes[neighbour].name << " Positions: " << nodes[neighbour].position.x << ", " << nodes[neighbour].position.y << '\n';
            }
        }
    }

    void BFS() {
        std::queue<int> frontier;
        std::unordered_set<int> explored;
        std::vector<int> cost(nodes.size(), -1);

        frontier.push(0);
        explored.insert(0);
        cost[0] = 0;

        while (!frontier.empty()) {
            int current = frontier.front();
            frontier.pop();

            std::cout << "Visited node: " << nodes[current].name
                << " Cost: " << cost[current]
                << " Position: " << nodes[current].position.x << ", "
                << nodes[current].position.y << '\n';

            points[current].color = Colors::GREY;

            for (int neighbor : nodes[current].neighbors) {
                if (explored.find(neighbor) == explored.end()) {
                    frontier.push(neighbor);
                    explored.insert(neighbor);
                    cost[neighbor] = cost[current] + 1;
                    points[neighbor].color = Colors::GREY;
                }
            }
            points[current].color = Colors::BLACK;
        }

    }

    void resetColors() {
        for (auto& point : points) {
            point.color = Colors::WHITE;
        }
    }
};
