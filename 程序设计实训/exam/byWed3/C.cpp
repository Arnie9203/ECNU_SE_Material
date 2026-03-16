#include <iostream>
#include <vector>

using namespace std;

vector<int> indegree;
vector<vector<int>> graph;
vector<bool> visited;

void dfs(int node, int &count)
{
    visited[node] = true;
    bool hasOutgoingEdges = false;

    for (int neighbor : graph[node])
    {
        if (!visited[neighbor])
        {
            hasOutgoingEdges = true;
            dfs(neighbor, count);
        }
    }

    if (!hasOutgoingEdges)
    {
        count++;
    }

    visited[node] = false;
}

int main()
{
    int n, m;
    cin >> n >> m;

    indegree.resize(n + 1, 0);
    graph.resize(n + 1);
    visited.resize(n + 1, false);

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        indegree[b]++;
    }

    int count = 0;

    for (int i = 1; i <= n; i++)
    {
        if (indegree[i] == 0 && !visited[i])
        {
            dfs(i, count);
        }
    }

    cout << count << endl;

    return 0;
}
