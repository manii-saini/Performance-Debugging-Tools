
#include <iostream>
#include <vector>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/connected_components.hpp>

using namespace std;
using namespace boost;

int main() {

    typedef adjacency_list<
        vecS,
        vecS,
        undirectedS
    > Graph;

    // Create graph with 6 vertices
    Graph g(6);

    // First component
    add_edge(0, 1, g);
    add_edge(1, 2, g);
    add_edge(0, 2, g);

    // Second component
    add_edge(3, 4, g);

    // Vertex 5 is isolated

    vector<int> component(6);

    // Find connected components
    int num = connected_components(
        g,
        make_iterator_property_map(
            component.begin(),
            get(vertex_index, g)
        )
    );

    cout << "Total Connected Components: "
         << num << endl;

    // Print component of each vertex
    for (int i = 0; i < 6; i++) {

        cout << "Vertex " << i
             << " belongs to Component "
             << component[i] << endl;
    }

    return 0;
}
