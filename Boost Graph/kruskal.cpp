
#include <iostream>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/kruskal_min_spanning_tree.hpp>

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
    add_edge(0, 1, 10, g);
    add_edge(0, 2, 6, g);
    add_edge(0, 3, 5, g);
    add_edge(1, 3, 15, g);
    add_edge(2, 3, 4, g);
    add_edge(1, 4, 8, g);
    add_edge(3, 4, 7, g);

    // Store MST edges
    vector<graph_traits<Graph>::edge_descriptor> mst;

    // Apply Kruskal algorithm
    kruskal_minimum_spanning_tree(
        g,
        back_inserter(mst)
    );

    int total_cost = 0;

    cout << "Minimum Spanning Tree:\n";

    for (auto e : mst) {

        int u = source(e, g);
        int v = target(e, g);
        int w = get(edge_weight, g, e);

        cout << u << " -- " << v
             << " Weight: " << w << endl;

        total_cost += w;
    }

    cout << "Total MST Cost: " << total_cost << endl;

    return 0;
}
