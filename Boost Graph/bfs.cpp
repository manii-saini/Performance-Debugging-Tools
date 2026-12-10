
#include <iostream>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/depth_first_search.hpp>

using namespace std;
using namespace boost;

struct MyDFSVisitor : default_dfs_visitor {

    template <typename Vertex, typename Graph>
    void discover_vertex(Vertex v, const Graph&) const {
        cout << v << " ";
    }
};

int main() {

    typedef adjacency_list<
        vecS, vecS, undirectedS
    > Graph;

    Graph g(5);

    add_edge(0, 1, g);
    add_edge(0, 2, g);
    add_edge(1, 3, g);
    add_edge(2, 4, g);

    cout << "DFS Traversal: ";

    depth_first_search(
        g,
        visitor(MyDFSVisitor())
            .root_vertex(0)
    );

    return 0;
}
