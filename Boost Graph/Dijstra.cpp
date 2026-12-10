
#include <iostream>
#include <vector>
#include <limits>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths.hpp>

using namespace std;
using namespace boost;

int main() {

    typedef adjacency_list<
        vecS,
        vecS,
        undirectedS,
        no_property,
        property<edge_weight_t, int>
    > Graph;

    Graph g(5);

    // Add weighted edges
    add_edge(0, 1, 4, g);
    add_edge(0, 2, 1, g);
    add_edge(2, 1, 2, g);
    add_edge(1, 3, 1, g);
    add_edge(2, 3, 5, g);
    add_edge(3, 4, 3, g);

    // Store shortest distances
    vector<int> distance(5);

    // Apply Dijkstra algorithm
    dijkstra_shortest_paths(
        g,
        0,
        distance_map(
            make_iterator_property_map(
                distance.begin(),
                get(vertex_index, g)
            )
        )
    );

    cout << "Shortest distances from node 0:\n";

    for (int i = 0; i < 5; i++) {
        cout << "Node " << i << " = "
             << distance[i] << endl;
    }

    return 0;
}
