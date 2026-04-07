#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;
//no longer need <memory> since smart pointers are apart of an added library with their own class methods

struct Edge {
    int to;
    double bandwidth;
};

struct Node {
    int id;
    vector<Edge> edges;
};

class RoutingEngine {
private:
    vector<Node*> nodes; //standard pointer instead of unique/smart pointer
    int numNodes;

public:
    RoutingEngine(int n) : numNodes(n) {
        for (int i = 0; i < n; i++) {
            Node* nextNode = new Node; //creating a new node 
            nextNode -> id = i;
            nodes.push_back(nextNode); //storing node in the heap
        }
    }

    ~RoutingEngine(){  //destructor
        for (size_t i = 0; i < nodes.size(); i++){
           delete nodes[i];
        }
    }



    void loadFromFile(const string& filename) {
        ifstream file(filename);
        int u, v;
        double bw;
        while (file >> u >> v >> bw) {
            nodes[u]->edges.push_back({v, bw});
        }
        file.close();
    }

    void printGraph() const {
        for (auto& node : nodes) {
            cout << "Node " << node->id << ": ";
            for (auto& e : node->edges) {
                cout << "-(" << e.bandwidth << ")-> "
                     << e.to << "  ";
            }
            cout << endl;
        }
    }

    bool dfs(int curr, int dest, double minBW,
             vector<bool>& visited, vector<int>& path) {
        visited[curr] = true;
        path.push_back(curr);

        if (curr == dest) return true;

        for (auto& edge : nodes[curr]->edges) {
            if (!visited[edge.to] && edge.bandwidth >= minBW) {
                if (dfs(edge.to, dest, minBW, visited, path))
                    return true;
            }
        }

        path.pop_back();
        return false;
    }

    vector<int> findPath(int source, int dest, double minBW) {
        vector<bool> visited(numNodes, false);
        vector<int> path;

        if (dfs(source, dest, minBW, visited, path)) {
            cout << "Path found (min BW >= " << minBW << "): ";
            for (size_t i = 0; i < path.size(); i++) {
                cout << path[i];
                if (i < path.size() - 1) cout << " -> ";
            }
            cout << endl;
        } else {
            cout << "No feasible path found." << endl;
        }

        return path;
    }
};

int main() {
    RoutingEngine engine(6);
    engine.loadFromFile("network.txt");

    cout << "=== Network Topology ===" << endl;
    engine.printGraph();

    cout << endl;
    cout << "=== Finding paths ===" << endl;
    engine.findPath(0, 5, 50);
    engine.findPath(0, 5, 100); //not possible since neither 2 nor 3 have a bandwidth capable of 100
    engine.findPath(0, 5, 200);

    return 0;
}