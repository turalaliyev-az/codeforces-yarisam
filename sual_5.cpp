#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200005;

// Qlobal dəyişənlər
vector<int> adj[MAXN];       // Ağac (parent -> children)
int parent_node[MAXN];       // Hər düyünün valideyni
int depth[MAXN];             // Dərinlik
int subtree_size[MAXN];      // Alt-ağacın ölçüsü
int heavy_child[MAXN];       // DSU üçün ağır uşaq
long long s1[MAXN];          // S1 dəyərləri
long long s2[MAXN];          // S2 dəyərləri
int global_cnt[MAXN];        // Qlobal dərinlik tezlikləri
int global_suffix[MAXN];     // Qlobal suffix cəmi

// DSU üçün dəyişənlər
int dsu_cnt[MAXN];           // Cari alt-ağacdakı dərinlik tezliyi
long long current_ss;        // Cari Sum of Squares (cnt^2 cəmi)

// 1. Dərinlik, Ölçü və Ağır Uşağı tapmaq üçün DFS
void dfs_prep(int u, int d) {
    depth[u] = d;
    subtree_size[u] = 1;
    heavy_child[u] = -1;
    int max_sz = -1;
    
    for (int v : adj[u]) {
        dfs_prep(v, d + 1);
        subtree_size[u] += subtree_size[v];
        if (subtree_size[v] > max_sz) {
            max_sz = subtree_size[v];
            heavy_child[u] = v;
        }
    }
}

// 2. S1 Dəyərlərini hesablamaq üçün DFS (Post-order)
void dfs_s1(int u) {
    s1[u] = global_suffix[depth[u]];
    for (int v : adj[u]) {
        dfs_s1(v);
        s1[u] += s1[v];
    }
}

// 3. DSU funksiyaları: Dərinlikləri əlavə etmək/silmək
void add_node(int u) {
    // Köhnə kvadratı çıx
    long long old_val = dsu_cnt[depth[u]];
    current_ss -= (old_val * old_val);
    
    // Artır
    dsu_cnt[depth[u]]++;
    
    // Yeni kvadratı əlavə et
    long long new_val = dsu_cnt[depth[u]];
    current_ss += (new_val * new_val);
    
    for (int v : adj[u]) {
        add_node(v);
    }
}

void remove_node(int u) {
    // Köhnə kvadratı çıx
    long long old_val = dsu_cnt[depth[u]];
    current_ss -= (old_val * old_val);
    
    // Azalt
    dsu_cnt[depth[u]]--;
    
    // Yeni kvadratı əlavə et
    long long new_val = dsu_cnt[depth[u]];
    current_ss += (new_val * new_val);
    
    for (int v : adj[u]) {
        remove_node(v);
    }
}

// 4. S2 Dəyərlərini hesablamaq üçün DSU on Trees
void dfs_dsu(int u, bool keep) {
    // Yüngül uşaqları emal et və təmizlə
    for (int v : adj[u]) {
        if (v != heavy_child[u]) {
            dfs_dsu(v, false);
        }
    }
    
    // Ağır uşağı emal et və saxla
    if (heavy_child[u] != -1) {
        dfs_dsu(heavy_child[u], true);
    }
    
    // Yüngül uşaqları və düyünün özünü əlavə et
    // (Ağır uşaq artıq əlavə olunub)
    // Özünü əlavə et:
    long long old_val = dsu_cnt[depth[u]];
    current_ss -= (old_val * old_val);
    dsu_cnt[depth[u]]++;
    long long new_val = dsu_cnt[depth[u]];
    current_ss += (new_val * new_val);
    
    // Yüngülləri əlavə et:
    for (int v : adj[u]) {
        if (v != heavy_child[u]) {
            add_node(v);
        }
    }
    
    // İndi current_ss u-nun alt-ağacı üçün hazırdır
    // Düstur: S2 = (Size^2 + Sum_Squares) / 2
    long long sz = subtree_size[u];
    s2[u] = (sz * sz + current_ss) / 2;
    
    if (!keep) {
        remove_node(u); // Özünü və uşaqları təmizlə
    }
}

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;

    // Təmizlik
    for (int i = 1; i <= n; i++) {
        adj[i].clear();
        parent_node[i] = i + 1; // Default: i -> i+1
        dsu_cnt[i] = 0;
        global_cnt[i] = 0;
    }
    dsu_cnt[n+1] = 0; // Təhlükəsizlik
    current_ss = 0;

    // Əlavə tilləri oxu
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (v > parent_node[u]) {
            parent_node[u] = v;
        }
    }

    // Ağacı qur (Tərs: parent -> child)
    for (int i = 1; i < n; i++) {
        adj[parent_node[i]].push_back(i);
    }

    // Addım 1: Prep
    dfs_prep(n, 1);

    // Qlobal Suffix hesabla
    for (int i = 1; i <= n; i++) global_cnt[depth[i]]++;
    global_suffix[n + 1] = 0;
    for (int i = n; i >= 1; i--) {
        global_suffix[i] = global_cnt[i] + global_suffix[i + 1];
    }

    // Addım 2: S1 hesabla
    dfs_s1(n);

    // Addım 3: S2 hesabla (DSU)
    dfs_dsu(n, false);

    // Cavab: sum(S1 - S2)
    long long ans = 0;
    for (int i = 1; i < n; i++) {
        ans += (s1[i] - s2[i]);
    }

    cout << ans << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}