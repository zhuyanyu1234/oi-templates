#pragma once
#include <algorithm>
#include <utility>
#include <vector>
namespace TreeLCA { // 树上最近公共祖先
class LCA { // 倍增法, O(n log n) 预处理, O(log n) 查询, 递归深度最深 O(n)
  private:
    std::vector<std::vector<int>> adj; // 邻接表
    std::vector<std::vector<int>> fa; // fa[x][i]: x 的 2^i 级祖先, 不存在时为 0
    int max0 = 0;                     // 祖先表的最高层, 满足 2^max0 > n
    int n = 0;                        // 点数

    void dfs(int x) { // 递归求出 x 子树内所有点的 dep 和 fa
        for (int i = 1; i <= max0; i++)
            if (fa[x][i - 1])
                fa[x][i] = fa[fa[x][i - 1]][i - 1];
            else
                break;
        for (int v : adj[x])
            if (v != fa[x][0]) {
                fa[v][0] = x;
                dep[v] = dep[x] + 1;
                dfs(v);
            }
    }

  public:
    std::vector<int> dep; // dep[x]: x 的深度(到根经过的边数), 根为 0

    LCA() {}
    LCA(int size) { init(size); }
    void init(int size) { // 初始化 size 个点(编号 1..size), 之前的边会被清空
        n = size;
        adj.assign(n + 5, {});
        max0 = 1;
        while ((1 << max0) <= n)
            max0++;
        fa.assign(n + 5, std::vector<int>(max0 + 1, 0));
        dep.assign(n + 5, 0);
    }
    void addEdge(int u, int v) { // 添加一条无向边
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void build(int rt) { // 以 rt 为根预处理, 先清空祖先表, 重新调用即换根
        for (int i = 1; i <= n; i++) // 不清的话换根后上一轮残留的祖先会跳错
            std::fill(fa[i].begin(), fa[i].end(), 0);
        fa[rt][0] = 0;
        dep[rt] = 0;
        dfs(rt);
    }
    int query(int u, int v) { // u 和 v 的最近公共祖先
        if (dep[u] > dep[v])
            std::swap(u, v);
        int delta = dep[v] - dep[u]; // 先把较深的 v 跳到和 u 同一深度
        for (int i = 0; (1 << i) <= delta; i++)
            if ((1 << i) & delta)
                v = fa[v][i];
        if (u == v)
            return u;
        // 从高位到低位, 跳之后祖先仍不同的就一起跳, 最后停在 lca 的两个儿子上
        for (int i = max0; i >= 0; i--)
            if (fa[u][i] != fa[v][i]) {
                u = fa[u][i];
                v = fa[v][i];
            }
        return fa[u][0];
    }
};
} // namespace TreeLCA
