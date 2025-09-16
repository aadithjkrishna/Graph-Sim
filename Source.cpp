#include "Source.h"

int main() {
    Renderer engine(1920, 1080, "Test");
    engine.Init();
    engine.Run();

    Graph graph;

    // Add 30 nodes labeled A to AD
    for (int i = 0; i < 30; ++i) {
        graph.addNode({ i % 10, i / 10 }, 'A' + i);  // Grid-like positions, labels from A-Z + [ for 27+...
    }

    // Add edges to make it connected and more interesting
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    graph.addEdge(5, 6);
    graph.addEdge(6, 7);
    graph.addEdge(7, 8);
    graph.addEdge(8, 9);

    graph.addEdge(0, 10);
    graph.addEdge(10, 11);
    graph.addEdge(11, 12);
    graph.addEdge(12, 13);
    graph.addEdge(13, 14);
    graph.addEdge(14, 15);
    graph.addEdge(15, 16);
    graph.addEdge(16, 17);
    graph.addEdge(17, 18);
    graph.addEdge(18, 19);

    graph.addEdge(19, 20);
    graph.addEdge(20, 21);
    graph.addEdge(21, 22);
    graph.addEdge(22, 23);
    graph.addEdge(23, 24);
    graph.addEdge(24, 25);
    graph.addEdge(25, 26);
    graph.addEdge(26, 27);
    graph.addEdge(27, 28);
    graph.addEdge(28, 29);

    // Add some cross links and cycles
    graph.addEdge(5, 15);
    graph.addEdge(15, 25);
    graph.addEdge(25, 5);  // cycle
    graph.addEdge(9, 19);
    graph.addEdge(19, 29);
    graph.addEdge(29, 0);  // back edge to root
    graph.addEdge(14, 21);
    graph.addEdge(3, 17);
    graph.addEdge(8, 12);

    graph.printGraph();
    graph.BFS();

    return 0;
}