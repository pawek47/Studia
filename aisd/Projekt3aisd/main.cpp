#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <array>
#include <utility>
#include <algorithm>
#include <cstdlib>
using namespace std;
typedef long long ll;

ll hungarian(const vector<vector<ll>>& w, int N) {
    const ll INF = (ll)4e18;
    vector<ll> u(N + 1, 0), v(N + 1, 0);
    vector<int> p(N + 1, 0), way(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv(N + 1, INF);
        vector<char> used(N + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = -1;
            ll delta = INF;
            for (int j = 1; j <= N; ++j) if (!used[j]) {
                ll cur = (-w[i0][j]) - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= N; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    ll tot = 0;
    for (int j = 1; j <= N; ++j) if (p[j]) tot += w[p[j]][j];
    return tot;
}

struct WeightedBlossom {
    static const ll INF = (ll)4e18;
    int n, n_x;
    struct E { int u, v; ll w; };
    vector<vector<E>> g;
    vector<ll> lab;
    vector<int> mate, slack, st, pa, S, vis;
    vector<vector<int>> flower_from, flower;
    queue<int> q;

    WeightedBlossom(int n_) : n(n_) {
        int sz = n * 2 + 1;
        g.assign(sz, vector<E>(sz));
        lab.assign(sz, 0);
        mate.assign(sz, 0); slack.assign(sz, 0); st.assign(sz, 0);
        pa.assign(sz, 0); S.assign(sz, 0); vis.assign(sz, 0);
        flower_from.assign(sz, vector<int>(n + 1, 0));
        flower.assign(sz, {});
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v) g[u][v] = E{u, v, 0};
    }
    void addEdge(int u, int v, ll w) {
        if (u == v) return;
        if (w > g[u][v].w) { g[u][v].w = w; g[v][u].w = w; }
    }
    ll e_delta(const E& e) { return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }
    void update_slack(int u, int x) {
        if (!slack[x] || e_delta(g[u][x]) < e_delta(g[slack[x]][x])) slack[x] = u;
    }
    void set_slack(int x) {
        slack[x] = 0;
        for (int u = 1; u <= n; ++u)
            if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) update_slack(u, x);
    }
    void q_push(int x) {
        if (x <= n) q.push(x);
        else for (int v : flower[x]) q_push(v);
    }
    void set_st(int x, int b) {
        st[x] = b;
        if (x > n) for (int v : flower[x]) set_st(v, b);
    }
    int get_pr(int b, int xr) {
        int pr = (int)(find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin());
        if (pr & 1) {
            reverse(flower[b].begin() + 1, flower[b].end());
            return (int)flower[b].size() - pr;
        }
        return pr;
    }
    void set_mate(int u, int v) {
        mate[u] = g[u][v].v;
        if (u > n) {
            E e = g[u][v];
            int xr = flower_from[u][e.u], pr = get_pr(u, xr);
            for (int i = 0; i < pr; ++i) set_mate(flower[u][i], flower[u][i ^ 1]);
            set_mate(xr, v);
            rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
        }
    }
    void augment(int u, int v) {
        for (;;) {
            int xnv = st[mate[u]];
            set_mate(u, v);
            if (!xnv) return;
            set_mate(xnv, st[pa[xnv]]);
            u = st[pa[xnv]], v = xnv;
        }
    }
    int get_lca(int u, int v) {
        static int t = 0; ++t;
        for (; u || v; swap(u, v)) {
            if (u == 0) continue;
            if (vis[u] == t) return u;
            vis[u] = t;
            u = st[mate[u]];
            if (u) u = st[pa[u]];
        }
        return 0;
    }
    void add_blossom(int u, int lca, int v) {
        int b = n + 1;
        while (b <= n_x && st[b]) ++b;
        if (b > n_x) ++n_x;
        lab[b] = 0; S[b] = 0;
        mate[b] = mate[lca];
        flower[b].clear();
        flower[b].push_back(lca);
        for (int x = u, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[mate[x]]), q_push(y);
        reverse(flower[b].begin() + 1, flower[b].end());
        for (int x = v, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[mate[x]]), q_push(y);
        set_st(b, b);
        for (int x = 1; x <= n_x; ++x) { g[b][x].w = 0; g[x][b].w = 0; }
        for (int x = 1; x <= n; ++x) flower_from[b][x] = 0;
        for (int xs : flower[b]) {
            for (int x = 1; x <= n_x; ++x)
                if (g[b][x].w == 0 || e_delta(g[xs][x]) < e_delta(g[b][x])) {
                    g[b][x] = g[xs][x]; g[x][b] = g[x][xs];
                }
            for (int x = 1; x <= n; ++x)
                if (flower_from[xs][x]) flower_from[b][x] = xs;
        }
        set_slack(b);
    }
    void expand_blossom(int b) {
        for (int x : flower[b]) set_st(x, x);
        int xr = flower_from[b][g[b][pa[b]].u], pr = get_pr(b, xr);
        for (int i = 0; i < pr; i += 2) {
            int xs = flower[b][i], xns = flower[b][i + 1];
            pa[xs] = g[xns][xs].u;
            S[xs] = 1; S[xns] = 0;
            slack[xs] = 0; set_slack(xns);
            q_push(xns);
        }
        S[xr] = 1; pa[xr] = pa[b];
        for (int i = pr + 1; i < (int)flower[b].size(); ++i) {
            int xs = flower[b][i];
            S[xs] = -1; set_slack(xs);
        }
        st[b] = 0;
    }
    bool on_found_edge(const E& e) {
        int u = st[e.u], v = st[e.v];
        if (S[v] == -1) {
            pa[v] = e.u; S[v] = 1;
            int nu = st[mate[v]];
            slack[v] = slack[nu] = 0;
            S[nu] = 0; q_push(nu);
        } else if (S[v] == 0) {
            int lca = get_lca(u, v);
            if (!lca) { augment(u, v); augment(v, u); return true; }
            else add_blossom(u, lca, v);
        }
        return false;
    }
    bool matching() {
        for (int i = 0; i <= n_x; ++i) { S[i] = -1; slack[i] = 0; }
        q = queue<int>();
        for (int x = 1; x <= n_x; ++x)
            if (st[x] == x && !mate[x]) { pa[x] = 0; S[x] = 0; q_push(x); }
        if (q.empty()) return false;
        for (;;) {
            while (q.size()) {
                int u = q.front(); q.pop();
                if (S[st[u]] == 1) continue;
                for (int v = 1; v <= n; ++v)
                    if (g[u][v].w > 0 && st[u] != st[v]) {
                        if (e_delta(g[u][v]) == 0) {
                            if (on_found_edge(g[u][v])) return true;
                        } else update_slack(u, st[v]);
                    }
            }
            ll d = INF;
            for (int b = n + 1; b <= n_x; ++b)
                if (st[b] == b && S[b] == 1) d = min(d, lab[b] / 2);
            for (int x = 1; x <= n_x; ++x)
                if (st[x] == x && slack[x]) {
                    if (S[x] == -1) d = min(d, e_delta(g[slack[x]][x]));
                    else if (S[x] == 0) d = min(d, e_delta(g[slack[x]][x]) / 2);
                }
            for (int u = 1; u <= n; ++u) {
                if (S[st[u]] == 0) {
                    if (lab[u] <= d) return false;
                    lab[u] -= d;
                } else if (S[st[u]] == 1) lab[u] += d;
            }
            for (int b = n + 1; b <= n_x; ++b)
                if (st[b] == b) {
                    if (S[b] == 0) lab[b] += d * 2;
                    else if (S[b] == 1) lab[b] -= d * 2;
                }
            q = queue<int>();
            for (int x = 1; x <= n_x; ++x)
                if (st[x] == x && slack[x] && st[slack[x]] != x && e_delta(g[slack[x]][x]) == 0)
                    if (on_found_edge(g[slack[x]][x])) return true;
            for (int b = n + 1; b <= n_x; ++b)
                if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
        }
        return false;
    }
    ll solve() {
        n_x = n;
        for (int i = 0; i <= n; ++i) { mate[i] = 0; st[i] = i; }
        ll wmax = 0;
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v) {
                flower_from[u][v] = (u == v ? u : 0);
                wmax = max(wmax, g[u][v].w);
            }
        for (int u = 1; u <= n; ++u) lab[u] = wmax;
        while (matching());
        ll tot = 0;
        for (int u = 1; u <= n; ++u)
            if (mate[u] > u) tot += g[u][mate[u]].w;
        return tot;
    }
};

int n, m;
vector<array<ll,3>> edges;

ll solveInstance() {
    map<pair<int,int>, ll> best;
    for (auto& e : edges) {
        int u = (int)e[0], v = (int)e[1]; ll w = e[2];
        if (u == v) continue;
        if (u > v) swap(u, v);
        auto key = make_pair(u, v);
        auto it = best.find(key);
        if (it == best.end() || it->second < w) best[key] = w;
    }
    vector<vector<int>> adj(n + 1);
    for (auto& kv : best) {
        int u = kv.first.first, v = kv.first.second;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    vector<int> col(n + 1, -1);
    bool bipartite = true;
    for (int s = 1; s <= n && bipartite; ++s) {
        if (col[s] != -1) continue;
        col[s] = 0;
        queue<int> bfs; bfs.push(s);
        while (!bfs.empty() && bipartite) {
            int u = bfs.front(); bfs.pop();
            for (int v : adj[u]) {
                if (col[v] == -1) { col[v] = col[u] ^ 1; bfs.push(v); }
                else if (col[v] == col[u]) { bipartite = false; break; }
            }
        }
    }

    if (bipartite) {
        vector<int> A, B, idxA(n + 1, 0), idxB(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            if (col[i] == 0) { idxA[i] = (int)A.size() + 1; A.push_back(i); }
            else if (col[i] == 1) { idxB[i] = (int)B.size() + 1; B.push_back(i); }
        }
        int N = max(A.size(), B.size());
        if (N == 0) return 0;
        vector<vector<ll>> w(N + 1, vector<ll>(N + 1, 0));
        for (auto& kv : best) {
            int u = kv.first.first, v = kv.first.second; ll ww = kv.second;
            int a, b;
            if (col[u] == 0) { a = idxA[u]; b = idxB[v]; }
            else             { a = idxA[v]; b = idxB[u]; }
            if (ww > w[a][b]) w[a][b] = ww;
        }
        return hungarian(w, N);
    } else {
        WeightedBlossom wb(n);
        for (auto& kv : best)
            wb.addEdge(kv.first.first, kv.first.second, kv.second);
        return wb.solve();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        cin >> n >> m;
        edges.assign(m, {});
        for (int i = 0; i < m; ++i) {
            ll u, v, w; cin >> u >> v >> w;
            edges[i] = {u, v, w};
        }
        cout << solveInstance() << "\n";
    }
    return 0;
}
