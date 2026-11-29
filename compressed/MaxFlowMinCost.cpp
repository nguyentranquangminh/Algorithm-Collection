struct MaxFlowMinCost {
        struct Edge {
            int from, to;
            int capa, flow;
            int cost;
            Edge(int _from = 0, int _to = 0, int _capa = 0, int _flow = 0, int _cost = 0) {
                from = _from; to = _to; capa = _capa; flow = _flow; cost = _cost;
            }
        };
        int n;
        vector<int> trace, dist;
        vector<bool> inQueue;
        vector<vector<int>> adj;
        vector<Edge> edges;
        void addEdge(int u, int v, int capa, int cost) {
            adj[u].push_back(edges.size());
            edges.push_back(Edge(u, v, capa, 0, cost));
            adj[v].push_back(edges.size());
            edges.push_back(Edge(v, u, 0, 0, -cost));
        }
        MaxFlowMinCost(int _n = 0) {
            n = _n;
            adj.assign(n + 1, vector<int>());
            trace.assign(n + 1, 0);
        }
        bool FordBellman(int s, int t) {
            dist.assign(n + 1, INF);
            inQueue.assign(n + 1, false);
            queue<int> q; q.push(s);
            dist[s] = 0; inQueue[s] = true;
            while (!q.empty()) {
                int u = q.front(); q.pop(); inQueue[u] = false;
 
                for (auto i : adj[u]) if (edges[i].capa > edges[i].flow) {
                    int v = edges[i].to, cost = edges[i].cost;
                    assert(v <= n);
                    if (minimize(dist[v], dist[u] + cost)) {
                        trace[v] = i;
                        if (!inQueue[v]) {
                            q.push(v);
                            inQueue[v] = true;
                        }
                    }
 
                }
            }
            //FOR(i, 0, 13) cout << dist[i] << "\n";
 
            return (dist[t] < INF);
        }
        pair<int, int> maxFlow(int s, int t) {
            int totFlow = 0, totCost = 0;
            while (FordBellman(s, t)) {
                int delta = INF;
                for (int u = t; u != s; u = edges[trace[u]].from)
                    minimize(delta, edges[trace[u]].capa - edges[trace[u]].flow);
                for (int u = t; u != s; u = edges[trace[u]].from) {
                    edges[trace[u]].flow += delta;
                    edges[trace[u] ^ 1].flow -= delta;
                } 
 
                totFlow += delta;
                totCost += dist[t] * delta;
            }
            return mp(totFlow, totCost);
        }
};
 