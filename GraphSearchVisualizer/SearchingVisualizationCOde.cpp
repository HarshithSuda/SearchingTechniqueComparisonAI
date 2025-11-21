#include <bits/stdc++.h>
#include <chrono>
#include <fstream>
#include "json.hpp" // Ensure json.hpp is in the same directory

using json = nlohmann::json;
using namespace std;

// --- Graph Structures ---
struct Edge {
    int to;
    int weight;
};

using GraphAdj = vector<vector<Edge>>;

struct Node {
    int id;
    int cost;
    int depth; // For IDFS
    Node* parent;
    
    // For Priority Queue (Min-Heap)
    bool operator>(const Node& other) const {
        return cost > other.cost;
    }
};

// --- Helper: Reconstruct Path ---
vector<int> reconstructPath(Node* endNode) {
    vector<int> path;
    Node* curr = endNode;
    while (curr != nullptr) {
        path.push_back(curr->id);
        curr = curr->parent;
    }
    reverse(path.begin(), path.end());
    return path;
}

// --- 1. Uniform Cost Search (UCS) ---
pair<vector<int>, int> UCS(const GraphAdj& graph, int start, int goal) {
    auto cmp = [](Node* a, Node* b) { return a->cost > b->cost; };
    priority_queue<Node*, vector<Node*>, decltype(cmp)> pq(cmp);
    unordered_map<int, int> minCost; // NodeID -> Cost
    vector<Node*> trash; // To delete memory later

    Node* root = new Node{start, 0, 0, nullptr};
    pq.push(root);
    minCost[start] = 0;
    trash.push_back(root);

    while (!pq.empty()) {
        Node* curr = pq.top();
        pq.pop();

        if (curr->id == goal) {
            auto p = reconstructPath(curr);
            int cost = curr->cost;
            for(auto n : trash) delete n; // Cleanup
            return {p, cost};
        }

        if (curr->cost > minCost[curr->id] && minCost.find(curr->id) != minCost.end()) continue;

        for (const auto& edge : graph[curr->id]) {
            int newCost = curr->cost + edge.weight;
            if (minCost.find(edge.to) == minCost.end() || newCost < minCost[edge.to]) {
                minCost[edge.to] = newCost;
                Node* child = new Node{edge.to, newCost, 0, curr};
                trash.push_back(child);
                pq.push(child);
            }
        }
    }
    for(auto n : trash) delete n;
    return {{}, -1};
}

// --- 2. Breadth First Search (BFS) ---
pair<vector<int>, int> BFS(const GraphAdj& graph, int start, int goal) {
    queue<Node*> q;
    unordered_set<int> visited;
    vector<Node*> trash;

    Node* root = new Node{start, 0, 0, nullptr};
    q.push(root);
    visited.insert(start);
    trash.push_back(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        if (curr->id == goal) {
            auto p = reconstructPath(curr);
            // BFS doesn't guarantee min cost in weighted graphs, but we calculate the path cost
            int finalCost = curr->cost; 
            for(auto n : trash) delete n;
            return {p, finalCost};
        }

        for (const auto& edge : graph[curr->id]) {
            if (visited.find(edge.to) == visited.end()) {
                visited.insert(edge.to);
                // In BFS, cost accumulates, but priority is just insertion order
                Node* child = new Node{edge.to, curr->cost + edge.weight, 0, curr}; 
                trash.push_back(child);
                q.push(child);
            }
        }
    }
    for(auto n : trash) delete n;
    return {{}, -1};
}

// --- 3. Depth First Search (DFS) ---
pair<vector<int>, int> DFS(const GraphAdj& graph, int start, int goal) {
    stack<Node*> s;
    unordered_set<int> visited; // Avoid cycles
    vector<Node*> trash;

    Node* root = new Node{start, 0, 0, nullptr};
    s.push(root);
    trash.push_back(root);

    while (!s.empty()) {
        Node* curr = s.top();
        s.pop();

        if (curr->id == goal) {
            auto p = reconstructPath(curr);
            int finalCost = curr->cost;
            for(auto n : trash) delete n;
            return {p, finalCost};
        }

        if (visited.find(curr->id) != visited.end()) continue;
        visited.insert(curr->id);

        for (const auto& edge : graph[curr->id]) {
            if (visited.find(edge.to) == visited.end()) {
                Node* child = new Node{edge.to, curr->cost + edge.weight, 0, curr};
                trash.push_back(child);
                s.push(child);
            }
        }
    }
    for(auto n : trash) delete n;
    return {{}, -1};
}

// --- 4. Iterative Deepening Search (IDFS) Helpers ---
// Recursive DLS (Depth Limited Search)
bool DLS(const GraphAdj& graph, int currID, int goal, int limit, int currentCost, vector<int>& path, unordered_set<int>& visited) {
    if (currID == goal) {
        path.push_back(currID);
        return true;
    }
    if (limit <= 0) return false;

    visited.insert(currID);

    for (const auto& edge : graph[currID]) {
        if (visited.find(edge.to) == visited.end()) {
            if (DLS(graph, edge.to, goal, limit - 1, currentCost + edge.weight, path, visited)) {
                path.push_back(currID); // Build path in reverse as we unwind recursion
                return true;
            }
        }
    }
    
    visited.erase(currID); // Backtrack
    return false;
}

pair<vector<int>, int> IDFS(const GraphAdj& graph, int start, int goal, int max_depth) {
    for (int i = 0; i <= max_depth; i++) {
        vector<int> path;
        unordered_set<int> visited;
        if (DLS(graph, start, goal, i, 0, path, visited)) {
            reverse(path.begin(), path.end());
            // Recalculate cost for display
            int totalCost = 0;
            for(size_t k=0; k<path.size()-1; ++k) {
                for(auto& e : graph[path[k]]) {
                    if(e.to == path[k+1]) { totalCost += e.weight; break; }
                }
            }
            return {path, totalCost};
        }
    }
    return {{}, -1};
}


// --- VISUALIZATION OUTPUT ---
void saveAllToJS(const GraphAdj& graph, 
                 map<string, pair<vector<int>, int>> results, 
                 int start, int goal, string filename) {
    json j;
    j["nodes"] = json::array();
    j["edges"] = json::array();
    j["algorithms"] = json::object();
    j["info"] = { {"start", start}, {"goal", goal} };

    int n = graph.size();

    // 1. Nodes
    for(int i = 0; i < n; ++i) {
        string color = "#97C2FC"; // Default Blue
        int size = 25;
        string label = to_string(i);

        if(i == start) { color = "#57E665"; size = 40; label += " (Start)"; }
        else if(i == goal)  { color = "#FF6B6B"; size = 40; label += " (Goal)"; }

        j["nodes"].push_back({
            {"id", i},
            {"label", label},
            {"color", { {"background", color} }},
            {"size", size},
            {"font", { {"face", "arial"} }}
        });
    }

    // 2. Edges (Structure Only)
    for(int u = 0; u < n; ++u) {
        for(const auto& edge : graph[u]) {
            if(u < edge.to) { // Avoid duplicates
                j["edges"].push_back({
                    {"from", u},
                    {"to", edge.to},
                    {"label", to_string(edge.weight)},
                    {"color", { {"color", "#E6E6E6"} }}, // Default Grey
                    {"width", 1},
                    {"dashes", true}
                });
            }
        }
    }

    // 3. Algorithm Paths
    for(auto const& [algoName, result] : results) {
        j["algorithms"][algoName] = {
            {"path", result.first},
            {"cost", result.second}
        };
    }

    ofstream file(filename);
    file << "const graphData = " << j.dump(4) << ";";
    file.close();
    cout << "Data saved to " << filename << endl;
}

// --- Main Driver ---
int main() {
    srand(time(0));
    int n = 40;
    GraphAdj graph(n);
    
    // Create Graph (Net structure)
    for(int i=0; i<n; i++){
        if (i < n - 1) { // Backbone
             int w = rand()%20 + 1;
             graph[i].push_back({i+1, w});
             graph[i+1].push_back({i, w});
        }
        for(int j=i+2; j<n; j++){ // Random connections
            if (rand() % 100 < 10) { 
                int w = rand()%50 + 1;
                graph[i].push_back({j, w});
                graph[j].push_back({i, w});
            }
        }
    }

    int start = 0;
    int goal = 35;

    cout << "Running Algorithms..." << endl;
    map<string, pair<vector<int>, int>> results;

    results["UCS"] = UCS(graph, start, goal);
    results["BFS"] = BFS(graph, start, goal);
    results["DFS"] = DFS(graph, start, goal);
    results["IDFS"] = IDFS(graph, start, goal, n*2); // Limit depth

    saveAllToJS(graph, results, start, goal, "graph_data.js");

    return 0;
}