#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <sstream>
#include <algorithm>

using namespace std;

struct Call {
    int from, to;
};

int dfs(int u, vector<vector<int>>& adj, vector<int>& depth, vector<bool>& visited) {
    visited[u] = true;
    int maxDepth = 0;
    for (int v : adj[u]) {
        if (!visited[v]) {
            maxDepth = max(maxDepth, dfs(v, adj, depth, visited));
        }
        else {
            maxDepth = max(maxDepth, depth[v]);
        }
    }
    depth[u] = maxDepth + (adj[u].empty() ? 0 : 1);
    return depth[u];
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int N;
    fin >> N;
    vector<vector<int>> adj(N + 1);
    string line;
    getline(fin, line);

    for (int i = 0; i < N; ++i) {
        if (!getline(fin, line)) break;
        stringstream ss(line);
        int u; ss >> u;
        int v;
        while (ss >> v)
            adj[u].push_back(v);
    }

    vector<int> depth(N + 1, 0);
    vector<bool> visited(N + 1, false);
    dfs(1, adj, depth, visited);

    vector<int> informed(N + 1, 0);
    informed[1] = 1;
    queue<int> canCall;
    canCall.push(1);
    vector<vector<Call>> timeline;

    int informedCount = 1;
    while (informedCount < N) {
        vector<Call> calls;
        queue<int> nextCallers;
        vector<int> nextInformed;

        int qSize = canCall.size();
        vector<pair<int, int>> callers;
        for (int i = 0; i < qSize; ++i) {
            int caller = canCall.front();
            canCall.pop();
            callers.push_back({ depth[caller], caller });
        }

        sort(callers.rbegin(), callers.rend());

        for (auto& p : callers) {
            int caller = p.second;
            
            int target = -1;
            int maxD = -1;
            for (int v : adj[caller]) {
                if (!informed[v] && depth[v] > maxD) {
                    maxD = depth[v];
                    target = v;
                }
            }
            if (target != -1) {
                calls.push_back({ caller, target });
                nextCallers.push(target);
                nextInformed.push_back(target);
                informed[target] = 1;
                informedCount++;
            }
            
            for (int v : adj[caller])
                if (!informed[v]) { canCall.push(caller); break; }
        }

        if (calls.empty()) break;
        timeline.push_back(calls);

        while (!nextCallers.empty()) {
            canCall.push(nextCallers.front());
            nextCallers.pop();
        }
    }

    fout << timeline.size() << "\n";
    for (auto& minute : timeline) {
        for (auto& c : minute)
            fout << c.from << " " << c.to << " ";
        fout << "\n";
    }

    fin.close();
    fout.close();
    return 0;
}
