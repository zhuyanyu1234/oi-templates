#pragma once
#include <algorithm>
#include <utility>
#include <vector>
namespace Biconnected { // 无向图的双连通分量
// 图用邻接表 g 表示: g[u] = {(v, id)}, id 是这条无向边的编号, 两端存的编号相同;
// 编号从 1 开始(0 留作"没有父边"), 重边照常处理, 自环会被忽略, 不要求连通
class EdgeBiconnected { // 边双连通分量, Tarjan O(n+m), 递归深度最深为 O(n)
  private:
    // dfn[x]: x 的 dfs 序; low[x]: x 子树内至多经一条返祖边能到的最小 dfn
    std::vector<int> dfn, low;
    std::vector<std::vector<int>> ans; // 每个边双连通分量包含的点
    std::vector<int> stk;              // dfs 过程中的点栈
    int tim = 0;                       // 时间戳
    // lst: 走到 x 所经过的边的编号
    void tarjan(int x, int lst,
                const std::vector<std::vector<std::pair<int, int>>> &g) {
        low[x] = dfn[x] = ++tim;
        stk.push_back(x);
        for (const auto &[v, id] : g[x]) {
            if (id == lst) // 只跳过走过来的那一条父边, 重边不会被误删
                continue;
            if (!dfn[v]) {
                tarjan(v, id, g);
                low[x] = std::min(low[x], low[v]);
            } else
                low[x] = std::min(low[x], dfn[v]);
        }
        // x 的子树到不了 x 上方, 栈里 x 及其上面的点构成一个边双
        if (dfn[x] == low[x]) {
            ans.emplace_back();
            int now;
            do {
                now = stk.back();
                stk.pop_back();
                ans.back().push_back(now);
            } while (now != x);
        }
    }

  public:
    EdgeBiconnected() {}
    // 求出所有边双连通分量: 各点集互不相交, 并起来恰为 1..n(孤立点单独成一组);
    // 返回内部结果的引用, 下一次调用 solve 后失效
    const std::vector<std::vector<int>> &
    solve(const std::vector<std::vector<std::pair<int, int>>> &g, int n) {
        dfn.assign(n + 5, 0);
        low.assign(n + 5, 0);
        ans.clear();
        stk.clear();
        tim = 0;
        for (int i = 1; i <= n; i++)
            if (!dfn[i])
                tarjan(i, 0, g);
        return ans;
    }
};
class PointBiconnected { // 点双连通分量, Tarjan O(n+m), 递归深度最深为 O(n)
  private:
    // dfn[x]: x 的 dfs 序; low[x]: x 子树内至多经一条返祖边能到的最小 dfn
    std::vector<int> dfn, low;
    std::vector<std::vector<int>> ans; // 每个点双连通分量包含的点
    std::vector<int> stk;              // dfs 过程中的点栈
    int tim = 0;                       // 时间戳
    void tarjan(int x, int lst,
                const std::vector<std::vector<std::pair<int, int>>> &g) {
        low[x] = dfn[x] = ++tim;
        stk.push_back(x);
        bool son = false; // x 在 dfs 树上有没有儿子
        for (const auto &[y, id] : g[x]) {
            if (id == lst) // 只跳过走过来的那一条父边, 重边不会被误删
                continue;
            if (!dfn[y]) {
                son = true;
                tarjan(y, id, g);
                low[x] = std::min(low[x], low[y]);
                // y 的子树到不了 x 上方, 栈里 y 及其上面的点连同 x 构成一个点双
                if (low[y] >= dfn[x]) {
                    ans.emplace_back();
                    int t;
                    do {
                        t = stk.back();
                        stk.pop_back();
                        ans.back().push_back(t);
                    } while (t != y);
                    ans.back().push_back(x);
                }
            } else
                low[x] = std::min(low[x], dfn[y]);
        }
        if (!lst && !son) { // 根没有儿子, 即孤立点(可以有自环), 单独算一个点双
            ans.push_back({x});
            stk.pop_back();
        }
    }

  public:
    PointBiconnected() {}
    // 求出所有点双连通分量: 割点会同时出现在多个点集中, 孤立点单独成一组;
    // 返回内部结果的引用, 下一次调用 solve 后失效
    const std::vector<std::vector<int>> &
    solve(const std::vector<std::vector<std::pair<int, int>>> &g, int n) {
        dfn.assign(n + 5, 0);
        low.assign(n + 5, 0);
        ans.clear();
        stk.clear();
        tim = 0;
        for (int i = 1; i <= n; i++)
            if (!dfn[i])
                tarjan(i, 0, g);
        return ans;
    }
};
} // namespace Biconnected
