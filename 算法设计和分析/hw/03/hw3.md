# hw3

⚠️ 如果没有特别说明，分析的时间复杂度都是最坏的情况下的。

### (Transpose of a Directed Graph. CLRS 22.1-3)

**有向图以邻接表存储:**

```pseudocode
function graphTrans(G, A):
    initialize an empty AdjacencyList A_T
    for each vertex u in G.V:
        for each vertex v in A[u]:
            insert(u, A_T[v])

    return A_T
```

A[u]是一个列表，保存了u的所有邻居节点v，我们将u插入A_T[v]中，也就是插入转置过后的链接表中。每个节点和每条表都被遍历了常数次。

算法的复杂度为$O(|V|+|E|)$。

**有向图以邻接矩阵存储**：

通过交换矩阵下标实现转置，只需要对上三角部分矩阵反转即可使矩阵全部元素反转。

```pseudocode
function graphTrans(G):
    size = G.size  // 图G的顶点数
    for i from 0 to size - 1:
        for j from i to size - 1:
            temp = G[i][j]
            G[i][j] = G[j][i]
            G[j][i] = temp
```

矩阵的规模是节点数的平方。

算法的复杂度为$O(|V|^2)$。

### (Cubic of Directed Graph. CLRS 22.1-5) 

**有向图以邻接表存储:**



```pseudocode
function computeG3ForAdjacencyList(G):
    // 初始化一个空的邻接表A_2
    A_2 = new AdjacencyList()
    // 这里做出的假设是邻接表中的每个链表数据结构是hashset，这样才能保证在O(1)时间内完成insert操作，并且保证edge不重复

    // 第一次迭代：计算G的平方
    for each vertex u in G.vertices:
        for each vertex v in G.adjacent[u]:
            insert(v, A_2[u])
            for each vertex w in G.adjacent[v]:
                insert(w, A_2[u])

    // 初始化一个空的邻接表A_3
    A_3 = new AdjacencyList()

    // 第二次迭代：计算G的立方
    for each vertex u in G.vertices:
        for each vertex v in A_2[u]:
            insert(v, A_3[u])
            for each vertex w in G.adjacent[v]:
                insert(w, A_3[u])

    return A_3
```

**时间复杂度分析：**

在第一次迭代中，对于每个顶点u，算法遍历u的每个邻接点v，然后对于每个邻接点v，再遍历其邻接点w。**最坏的情况相当于两个内循环遍历了图G的所有顶点，$|V|$个元素**，因此时间复杂度为$O(|V^3|)$。在第二次迭代中，算法再次遍历图G，类似于第一次迭代，因此时间复杂度也是$O(|V^3|)$。综合两次迭代，总时间复杂度为$O(|V^3|)$。

这种分析是基于最坏的情况的稠密图，其中几乎每个顶点都与其他所有顶点相连。在稀疏图中，实际的运行时间可能会低于这个估计，因为每个顶点的出度可能远低于$|V|$。

**有向图以邻接矩阵存储**：

​	设邻接矩阵为$A$，则$A\cdot A\cdot A$则为l立方图，只需要矩阵相乘即可。

```pseudocode
function computeG3ForAdjacencyMatrix(G):
    n = G.length  // 图G的顶点数
    G2 = multiplyAdjacencyMatrices(G, G)  // 计算G的平方
    G3 = multiplyAdjacencyMatrices(G, G2)  // 计算G的立方

    return G3

function multiplyAdjacencyMatrices(A, B):
    n = A.length
    result = new Matrix(n, n)  // 创建一个新的矩阵
    for i from 0 to n - 1:
        for j from 0 to n - 1:
            for k from 0 to n - 1:
                result[i][j] = result[i][j] or (A[i][k] and B[k][j])

    return result
```

**时间复杂度分析**：

矩阵乘法的时间复杂度为$O(|V|^{3})$。需要进行两次矩阵乘法，一次计算G的平方，一次计算G的立方。总的时间复杂度为$O(|V|^{3})$。

但是，使用`Strassen`算法理论上可以将复杂度降低至$O(|V|^{lg7})$.

### (Universal Source. CLRS 22.1-6)

```pseudocode
function findUniversalSource(adjMatrix):
    n = adjMatrix.length
    candidate = 0

    // 通过遍历矩阵的行来确定候选通用源
    for i from 1 to n - 1:
        if adjMatrix[candidate][i] == 0:
            // 如果在候选行中找到一个0，则当前候选不能是通用源
            // 下一个顶点成为新的候选通用源
            candidate = i

    // 验证候选通用源的出度和入度
    for i from 0 to n - 1:
        if (i != candidate and adjMatrix[candidate][i] == 0) or (adjMatrix[i][candidate] == 1):
            // 如果候选通用源到其他顶点没有出边，或者其他顶点到候选通用源有入边
            // 则该顶点不是通用源
            return -1 // 图中不存在通用源点

    // 如果所有检查都通过，则该顶点是通用源
    return candidate
```

**正确性分析：**

- 算法开始时假设顶点0是通用源的候选。然后算法检查每个顶点i（从1到n-1），如果在候选通用源的行中找到一个0，这意味着候选通用源到顶点没有出边，那么候选通用源不能有出度|V|-1，顶点i成为新的候选（因为在i之前的，除了对角线上的值都是1，所以说之前的出顶点的入度至少是1，所以不可能成为候选者）。
- 在确定最终候选通用源后，算法通过检查该候选的行是否全部为0（意味着出度为$|V|-1$，因为自身不计入出度）和列是否除了自身外全部为1（意味着入度为0）来验证其是否真的是通用源。
- 如果在任何时候发现候选通用源的行中有一个1，或者在其列中除了自身外有一个0，算法就会返回不存在通用源点。
- 如果候选通用源通过所有检查，那么就找到了通用源点。

该算法的运行时间是$O(|V|)$，因为它通过两次遍历邻接矩阵的行和列来完成检查，每次遍历的复杂度是$O(|V|)$。

### (Counting Simple Paths. CLRS 22.4-2)

将G拓扑排序，这个问题就可以被转化为一个类似于“上台阶”的经典的动态规划问题。拓扑排序和这个DP的时间复杂度都是线性的。

``` pseudocode
function FindSimplePaths(G, s, t):
    // 对图G进行拓扑排序
    topologicalSort(G)

    // 初始化DP映射，键是从s到t的顶点（包括s和t）
    DP = map with keys as vertices from s to t in G after topological sort
    DP[s] = 1  // 从s到s的简单路径数为1

    // 遍历每个顶点，按拓扑排序的顺序
    for each vertex i from s to t in topological order:
        // 遍历顶点i的所有出边顶点v
        for each vertex v in outgoing vertices of i:
            DP[v] = DP[v] + DP[i]  // 累加从s到v的路径数

    // 返回从s到t的简单路径数
    return DP[t]

```

### (Arbitrage. CLRS 24-3)

**a.**

1. 将汇率表`R`转换为图`G`，每个节点代表一种货币`ci`，并且从`ci`到`cj`的边有一个权重`-ln((1 - ε) * R[i, j])`。取负对数的原因是，汇率的乘积变成了权重的和，找到一个产生利润的循环对应于在图中找到一个负循环。

   
   $$
   \begin{align*}
   (1-\epsilon )^k \cdot R[i_1, i_2] \cdot R[i_2, i_3] \cdots R[i_k, i_1] &> 1 \\
   k\cdot \ln (1-\epsilon) +\ln R[i_1, i_2] + \ln R[i_2, i_3] + \cdots + \ln R[i_k, i_1] &\gt 0 \\
   -\ln ((1- \epsilon) \cdot R[i_1, i_2]) -\ln ((1- \epsilon) \cdot R[i_2, i_3]) -\ln ((1- \epsilon) \cdot R[i_k, i_1]) &\lt 0 \\
   \end{align*}
   $$
   
2. 在构造的图`G`中添加一个新的节点$v_0$，并为所有的$v_i ∈ V$添加权重为0的边$(v_0, v_i)$，运行 `bellmanFord`算法，最后返回 `bellmanFord`函数的布尔结果即可。

```pseudocode
function bellmanFord(G, source):
    // 初始化距离表，所有距离设置为无穷大
    distance = array of length n, filled with infinity
    predecessor = array of length n, filled with null

    // 将起点到自己的距离设为0
    distance[source] = 0

    // 进行n-1次松弛操作
    for i from 1 to n - 1:
        for each edge (u, v) in G.edges:
            // 如果可以通过u到v的边进一步减少距离，则更新距离表和前驱节点
            if distance[u] + G.weight(u, v) < distance[v]:
                distance[v] = distance[u] + G.weight(u, v)
                predecessor[v] = u

    // 检测负权重循环
    for each edge (u, v) in G.edges:
        if distance[u] + G.weight(u, v) < distance[v]:
            return (true, predecessor) // 发现负权重循环

    return (false, predecessor) // 未发现负权重循环
```

```pseudocode
function findArbitrage(R, ε, n):
	// 创建一个新的图G，包含一个额外的顶点v_0
    G = createGraph(n+1)
    for i from 1 to n:
        for j from 1 to n:
            if i != j:
                // 使用负对数转换权重
                weight = -log((1 - ε) * R[i, j])
                G.addEdge(i, j, weight)
                
	// 添加从v_0到所有其他顶点的权重为0的边
    for i from 1 to n:
        G.addEdge(0, i, 0)
    
    // 仅在新添加的v_0节点上运行一次Bellman-Ford算法
    (found, _) = bellmanFord(G, 0)
    return found
```

**时间复杂度分析**:

创建图需要$O(n^2)$时间。

Bellman-Ford算法的运行时间是$O(|V||E|)$。由于图是完全的，并且添加上了新的节点$v_0$，$E = n(n-1) + n$，简化为$O(n^3)$。

因此，总运行时间是$O(n^3)$。

**b.**

```pseudocode
function findNegativeCycle(G, predecessor):
    // 执行一次额外的松弛操作来识别负权重循环的一个顶点
    for each edge (u, v) in G.edges:
        if distance[u] + G.weight(u, v) < distance[v]:
            // v 是负权重循环中的一个顶点
            return v
    return null

function printNegativeCycle(G, start, predecessor):
    // 找到负权重循环的一个顶点
    cycle_vertex = findNegativeCycle(G, predecessor)
    if cycle_vertex is null:
        return "No negative-weight cycle"

    // 追踪循环直到返回到起始顶点
    cycle = []
    current = cycle_vertex
    while True:
        cycle.add(current)
        current = predecessor[current]
        if current == cycle_vertex:
            break

    // 逆转序列以获得正确的起始顶点
    cycle.reverse()
    return cycle

(found, predecessor) = bellmanFord(G, 0)
if found:
    cycle = printNegativeCycle(G, 0, predecessor)
    print "Negative-weight cycle found:", cycle
else:
    print "No negative-weight cycle"
```

**时间复杂度分析**:

`findNegativeCycle`函数中的额外松弛操作需要$O(|E|)$时间。

`printNegativeCycle`函数中，我们最多追踪每个顶点一次来识别循环，这需要$O(|V|)$时间。

总的运行时间是`bellmanFord`算法的运行时间$O(|V||E|)$加上寻找并打印循环的时$间O(|V| + |E|)$，因此总的运行时间为$O(|V||E|)$。

由于图是完全的，简化为$O(n^3)$。

### (Strongly Connected Components Maintaining.)

**a.**

当删除图中的一条边时，这可能会影响一个或多个SCC。如果删除的边不在任何SCC中，那么SCC不会改变。如果边在SCC中，我们需要检查这条边的删除是否分割了SCC。算法如下：

1. 当删除边`(u, v)`时，首先检查`u`和`v`是否在同一个SCC中。如果不是，SCC保持不变。
2. 如果`u`和`v`在同一个SCC中，使用DFS从`v`开始探索，看看`u`是否仍然可达。
3. 如果`u`可达，则SCC保持不变；如果`u`不可达，那么原来的SCC已经被分割两个SCC，分别从`u`和`v`开始进行DFS，识别由删除边产生的新SCC。
4. 用上一步中找到的新SCC替换包含`u`和`v`的原SCC。

```pseudocode
// 假设G是有向图，S是SCC的列表
function MaintainSCCOnEdgeDeletion(G, S, m):
    // 对所有m条边进行操作
    for i from 1 to m:
        (u, v) = G.getEdgeToBeDeleted() // 获取要删除的边
        G.deleteEdge(u, v) // 删除边
        if SameSCC(u, v, S): // 检查u和v是否在同一个SCC中
            if not Reachable(G, v, u): // 如果u不再可达v
                UpdateSCC(G, u, v, S) // 更新SCC信息

// 检查两个顶点是否属于同一个强连通分量
function SameSCC(u, v, S):
    return S[u] == S[v]

// 使用DFS检查在删除边之后v是否仍然可以到达u
function Reachable(G, v, u):
    visited = set()
    DFS(G, v, visited)
    return u in visited

// 进行深度优先搜索
function DFS(G, v, visited):
    visited.add(v)
    for each w in G.adjacent(v):
        if w not in visited:
            DFS(G, w, visited)

// 更新SCC信息
function UpdateSCC(G, u, v, S):
    // 从u和v开始进行DFS，以寻找新的SCC
    newSCC = set()
    DFS(G, u, newSCC)
    for each vertex in newSCC:
        S[vertex] = newSCC_ID // 分配新的SCC标识符
```

**时间复杂度分析：**

对以上算法中的每一步进行分析：

1. **判断`u`和`v`是否在同一个SCC中**。可以通过查找SCC的标识数组来实现，这通常在执行SCC算法如`Kosaraju`算法后得到。这一步可以在$O(1)$时间内完成。
2. **使用DFS从`v`开始探索**。如 果在删除边`(u, v)`后，我们仍然可以从`v`到达`u`，那么原来的SCC保持不变。DFS的时间复杂度为$O(|V| +| E|)$。
3. **如果`u`不可达**，需要对`u`和`v`进行新的DFS来识别新的SCC。这一步的时间复杂度也是$O(|V| +| E|)$。
4. **更新SCC信息**。这可能涉及到更新SCC的标识数组，以及可能的SCC列表，通常可以在$O(|V|)$时间内完成。

综上，时间复杂度应该是$O(|V| +| E|)$。

**b.**

可以采用以下算法：

1. **初始化**：首先，运行一个`Kosaraju`算法来找到图中所有的SCC，并记录每个顶点属于哪个SCC。
2. **删除边并检测SCC变化**：当删除一条边`(u, v)`时，进行以下步骤：
   - 检查`u`和`v`是否属于同一个SCC。如果不是，SCC不变，无需进一步操作。
   - 如果`u`和`v`属于同一个SCC，那么可能需要更新SCC。使用DFS或BFS从`v`开始，检查`u`是否仍可达。
   - 如果`u`不可达，那么原来的SCC已分裂。从`u`开始新的DFS或BFS，确定新的SCC，并更新SCC标识数组。
3. **更新SCC标识数组**：如果发现SCC分裂，更新所有受影响的顶点的SCC标识符。
4. **重复步骤2**：对每条边重复上述步骤，直到所有边都被检查过。

其实就是将**a.**中的算法迭代m次。

**时间复杂度分析：**

1. 初始化SCC的运行时间为$O(|V| + |E|)$。
2. 对于每次删除操作，检查是否在同一SCC中的时间为$O(1)$。
3. 如果需要，从`v`进行DFS的时间为$O(|V| + |E|)$，在最坏的情况下，每次删除都可能导致对整个图进行一次完全搜索。
4. 如果SCC分裂，则更新SCC标识数组的时间为$O(|V|)$，因为最坏情况下可能需要更新图中所有顶点的SCC标识。

因此，对于所有$m$条边的删除，最坏情况下算法的总运行时间为$O(m \cdot (|V| + |E|))$。