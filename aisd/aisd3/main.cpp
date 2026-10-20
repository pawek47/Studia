#include <cstdio>

long long hungarianRect(const int* a, int p, int q) {
    const int INF = 0x3f3f3f3f;
    int stride = q + 1;
    int* u = new int[p + 1];
    int* v = new int[q + 1];
    int* way = new int[q + 1];
    int* match = new int[q + 1];
    int* minv = new int[q + 1];
    char* used = new char[q + 1];
    for (int i = 0; i <= p; ++i) u[i] = 0;
    for (int j = 0; j <= q; ++j) { v[j] = 0; way[j] = 0; match[j] = 0; }
    for (int i = 1; i <= p; ++i) {
        match[0] = i;
        int j0 = 0;
        for (int j = 0; j <= q; ++j) { minv[j] = INF; used[j] = 0; }
        do {
            used[j0] = 1;
            int i0 = match[j0], j1 = -1, delta = INF;
            const int* row = a + (long long)i0 * stride;
            int ui0 = u[i0];
            for (int j = 1; j <= q; ++j) if (!used[j]) {
                int cur = row[j] - ui0 - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= q; ++j) {
                if (used[j]) { u[match[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (match[j0] != 0);
        do { int j1 = way[j0]; match[j0] = match[j1]; j0 = j1; } while (j0);
    }
    long long tot = 0;
    for (int j = 1; j <= q; ++j)
        if (match[j]) tot += (long long)(-a[(long long)match[j] * stride + j]);
    delete[] u; delete[] v; delete[] way; delete[] match; delete[] minv; delete[] used;
    return tot;
}

long long solveInstance(int n, int m, const int* eu, const int* ev, const int* ew) {
    int* head = new int[n + 1];
    for (int i = 0; i <= n; ++i) head[i] = -1;
    int cap2 = 2 * m + 1;
    int* to = new int[cap2];
    int* nxt = new int[cap2];
    int ec = 0;
    for (int i = 0; i < m; ++i) {
        int x = eu[i], y = ev[i];
        if (x == y) continue;
        to[ec] = y; nxt[ec] = head[x]; head[x] = ec; ++ec;
        to[ec] = x; nxt[ec] = head[y]; head[y] = ec; ++ec;
    }

    int* col = new int[n + 1];
    for (int i = 0; i <= n; ++i) col[i] = -1;
    int* q = new int[n + 1];
    bool bip = true;
    for (int s = 1; s <= n && bip; ++s) {
        if (col[s] != -1) continue;
        col[s] = 0;
        int hd = 0, tl = 0;
        q[tl++] = s;
        while (hd < tl && bip) {
            int u0 = q[hd++];
            for (int e = head[u0]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (col[w] == -1) { col[w] = col[u0] ^ 1; q[tl++] = w; }
                else if (col[w] == col[u0]) { bip = false; break; }
            }
        }
    }

    long long ans = 0;
    if (bip) {
        int* idA = new int[n + 1];
        int* idB = new int[n + 1];
        for (int i = 0; i <= n; ++i) { idA[i] = 0; idB[i] = 0; }
        int pA = 0, pB = 0;
        for (int v0 = 1; v0 <= n; ++v0) if (head[v0] != -1) {
            if (col[v0] == 0) idA[v0] = ++pA;
            else idB[v0] = ++pB;
        }
        if (pA > 0 && pB > 0) {
            bool swapSides = (pA > pB);
            int p = swapSides ? pB : pA;
            int qn = swapSides ? pA : pB;
            int stride = qn + 1;
            long long matSize = (long long)(p + 1) * stride;
            int* a = new int[matSize];
            for (long long i = 0; i < matSize; ++i) a[i] = 0;
            for (int i = 0; i < m; ++i) {
                int x = eu[i], y = ev[i], w = ew[i];
                if (x == y) continue;
                int ra, cb;
                if (col[x] == 0) { ra = idA[x]; cb = idB[y]; }
                else             { ra = idA[y]; cb = idB[x]; }
                int row = swapSides ? cb : ra;
                int colIdx = swapSides ? ra : cb;
                int c = -w;
                long long pos = (long long)row * stride + colIdx;
                if (c < a[pos]) a[pos] = c;
            }
            ans = hungarianRect(a, p, qn);
            delete[] a;
        }
        delete[] idA; delete[] idB;
    }

    delete[] head; delete[] to; delete[] nxt; delete[] col; delete[] q;
    return ans;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) break;
        int sz = m > 0 ? m : 1;
        int* eu = new int[sz];
        int* ev = new int[sz];
        int* ew = new int[sz];
        for (int i = 0; i < m; ++i) {
            if (scanf("%d %d %d", &eu[i], &ev[i], &ew[i]) != 3) { eu[i] = ev[i] = ew[i] = 0; }
        }
        printf("%lld\n", solveInstance(n, m, eu, ev, ew));
        delete[] eu; delete[] ev; delete[] ew;
    }
    return 0;
}
