# hw4

## [Currency Exchange. CLRS 15.3-6] 

#### $c_k = 0$

我们假设每次交易的手续费  $c_k$  总是零。设  $k$  是在从货币 $1$ 到货币  $n$  的最优交易序列  $s$  中出现的某一种货币。让  $p_k$  表示序列的前半部分，即从货币 $1$ 交换到货币  $k$  的交易序列，而  $q_k$  表示序列的剩余部分，即从货币  $k$  交换到货币  $n$  的交易序列。

证明如下：

如果  $p_k$  不是从货币 $1$ 到货币  $k$  的最优交易序列，而存在另一个序列  $p'_k$  是最优的，那么组合序列  $p'_k q_k$  将比原序列  $s$  更优，这与  $s$  是最优序列相矛盾。因此， $p_k$  必须是从货币 $1$ 到货币  $k$  的最优交易序列。同理可以证明， $q_k$  必须是从货币  $k$  到货币  $n$  的最优交易序列。

#### $c_k \neq  0$

当 $ c_k \neq 0 $ 的时候，我们可以通过一个反例来说明不总是成立，假设 $ r_{ij} = 100 $ 对于任意 $ i < j $ 且 $ i,j \neq 1 $，此时的 $ c_1 = 0 $，$ c_2 = 0 $，$ c_k = 1000000000 $ （$ k = 3,4,\ldots $）。从 $1$ 到 $n$ 的最优解一定是两次交换到 $n$ 。假设这过程中是从 $1$ 到 $i$ ，再从 $i$ 到 $n$ 。但是我们很容易发现 $i$ 到 $n$ 的最优解也是交换两次，而不是直接交换。因此不满足最优子结构。

## [MST with one smaller edge. CLRS 23.1-11] 

#### 算法描述

将新的较轻的边加入到现有的MST中，然后移除导致最小生成树成环的最重的边。其中，使用`DFS`来实现 `findMaxWeightEdgeInCycle` 函数。

```pseudocode
modifyMST(graph G, MST T, Edge (u, v), weight newWeight):
    // 将边 (u, v) 的权重减少
    setWeight(G, (u, v), newWeight)

    // 将边 (u, v) 添加到 T 中
    addEdge(T, (u, v))

    // 找到在添加 (u, v) 后形成的环中权重最大的边
    maxEdge = findMaxWeightEdgeInCycle(T, (u, v))

	// 删掉权重最大的边
    removeEdge(T, maxEdge)

    return T
```

以下是`findMaxWeightEdgeInCycle` 函数的实现：

```pseudocode
// 用DFS找到包含边(u, v)的环，并返回权重最大的边
findMaxWeightEdgeInCycle(MST T, Edge (u, v)):
    visited = array of false for each vertex in T
    parent = array of null for each vertex in T
    maxEdge = null
    maxWeight = -∞

    // 从顶点u开始DFS
    DFS(u, v, visited, parent, T, &maxEdge, &maxWeight)

    return maxEdge

// 辅助函数，通过DFS寻找环，并更新最大权重边
DFS(u, origin, visited, parent, T, maxEdge, maxWeight):
    visited[u] = true
    for each (u, w) in AdjacencyList of u in T:
        if not visited[w]:
            parent[w] = u
            DFS(w, origin, visited, parent, T, maxEdge, maxWeight)
        else if w != parent[u] and w == origin:
            // 环被找到，更新最大权重边
            updateMaxEdge(u, w, T, maxEdge, maxWeight)

// 更新环中的最大权重边
updateMaxEdge(u, w, T, maxEdge, maxWeight):
    // 追溯回环的起点，找到最大权重的边
    while u != w and u != null:
        if T.getWeight(u, parent[u]) > maxWeight:
            maxWeight = T.getWeight(u, parent[u])
            maxEdge = (u, parent[u])
        u = parent[u]

```

#### 算法正确性

- 最小生成树$T$是原图$G$的一个子图，它包含了所有的顶点但只有部分的边。当一条不在$T$中的边$e'$的权重减少后，加入这条边到$T$不会改变它是一个生成树的事实，因为任何两个顶点之间仍然只有一条路径。加入边$e'$会形成一个环，因为在$T$中添加任何一条新边都会形成一个环。在形成的环中移除权重最大的边可以确保新生成的树的权重尽可能小，因为我们移除了环中权重最大的边来断开环。移除环中权重最大的边之后，新的生成树包含了所有的顶点并且是连通的。同时，由于我们只是减少了一个边的权重，并且保证了其他边的权重不变，所以新的生成树是最小的。

#### 时间复杂度

- `setWeight(G, (u, v), newWeight)`：这是对图的一次简单操作，通常可以认为是$O(1)$的时间复杂度。
- `addEdge(T, (u, v))`：向树中添加一条边是一个$O(1)$的操作。
- `findMaxWeightEdgeInCycle(T, (u, v))`：
  - 进行深度优先搜索通常需要$O(V + E)$的时间复杂度，在最小生成树中$E = V - 1$，所以这部分的时间复杂度是$O(V)$。
  - `updateMaxEdge`函数在环中追溯并更新最大权重边。在最坏的情况下，这个环可能包括了除了一条边之外的所有顶点，因此这个操作的时间复杂度为$O(V)$。
- `removeEdge(T, maxEdge)`：从树中移除一条边是$O(1)$的操作。

因此，整个`modifyMST`函数的时间复杂度主要由`findMaxWeightEdgeInCycle`函数中的`DFS`搜索决定，总的时间复杂度是$O(V)$。

## [Max-flow on graph with vertex capacities. CLRS 26.1-7]

对于  $G$  中的每个顶点  $v$ ，我们将其分成两个顶点  $v_1$  和  $v_2$ ，并在这两个顶点之间添加一条容量为  $l(v)$  的边，这表示顶点的容量限制。顶点  $v$  的所有入边现在变为指向  $v_1$  的入边，而所有出边变为从  $v_2$  出发的出边。

在新的流网络  $G'=(V', E')$  中，对于每一个原图  $G$  中的顶点  $v$ ，在  $V'$  中创建两个顶点  $v_1$  和  $v_2$ 。然后，在  $E'$  中添加一条边  $(v_1, v_2)$ ，并设置其容量  $c'(v_1, v_2) = l(v)$ 。

对于  $G$  中的每一条边  $(u, v)$ ，在  $E'$  中创建一条边  $(u_2, v_1)$ ，并设置其容量为  $c(u_2, v_1) = c(u, v)$ 。

将  $G$  的源点  $s$  对应到新图中的  $s_1$ ，汇点  $t$  对应到新图中的  $t_2$ 。

新图  $G'$  有  $2|V|$  个顶点和  $|E|+|V|$  条边。

#### 为什么这样添加的顶点数量是最少的？ 

对于 $l(v)$ 没有起到约束作用的点，并不需要为其增加额外的边或者点进行约束；对那些点的容量约束发挥作用的点，我们是无法通过添加边来直接满足约束作用的，因为添加边只会放宽相应约束。因此对于每个这样的点，都至少要添加一个点和一条边来满足要求。因此，一个点和一条边是每次改动的最小代价。

## [Transportation Networks.]

#### 算法描述

构造图 $ G $，我们对于 $ i=1,...,n $，有一个顶点 $ v_i $ 对应于图中的 $ n $ 个城市，并且顶点 $ v_i $ 和 $ v_j $ 之间有一条边，其成本为 $ c_{i,j} $。

构造图 $ G_{sky} $，它先克隆图 $ G $ ，并且额外增加了一个代表天空的顶点 $sky$。我们在顶点 $ v_i $ 和 $sky$ 之间添加了一条边，成本为 $ a_i $。

给定成本矩阵 $c_{i,j}$ 和 $a_i$，该函数执行以下步骤：

1. 使用 `Kruskal` 算法在 $G$ 上生成最小生成树 $T$。
2. 使用 `Kruskal` 算法在 $G_{sky}$ 上生成最小生成树 $T_{sky}$。
3. 如果 $T$ 的成本低于 $T_{sky}$，则实际使用的最小生成树为 $T$，否则为 $T_{sky}$。
4. 初始化空列表 $airports$ 和 $roads$。
5. 遍历所有顶点，如果 $T_{actual}$ 中存在边 $(v_i, air)$，则将 $i$ 添加到 $airports$。
6. 遍历所有顶点对，如果 $T_{actual}$ 中存在边 $(v_i, v_j)$，则将 ${i, j}$ 添加到 $roads$。
7. 返回 $airports$ 和 $roads$ 列表。

```pseudocode
planTransit(costs c_{i,j}, a_i):
    	generate the graph G and G_sky as described above
        T = KRUSKAL(G) 
        T_sky = KRUSKAL(G_sky)
        if cost(T) < cost(T_sky):
    		T_actual = T
        else:
    		T_actual = T_sky
        airports = []
        roads = []
        for i = 1,...n:
    		if {v_i, air} is an edge in T_actual:
    			airports.add(i)
        	for j =1,...,n:
    			if {v_i, v_j} is an edge in T_actual:
    				roads.add({i,j})
        return airports, roads
```

#### 正确性的说明

1. 如果最优解没有包括机场，那么最优解由在 $G$ 上的最小生成树给出，即仅使用道路的最小成本解。
2. 如果最优解使用了机场，那么成本由在 $G_{sky}$ 上的最小生成树给出。

上述伪代码返回这两者中的较优解。

#### 时间复杂度说明

上述算法中最耗时的操作是`Line 3`和`Line 4`的 `Kruskal` 算法，时间复杂度为$O(n^2 \log(n))$，后面的循环时间复杂度为$O(m + n)$。因此，总时间复杂度为$O(n^2 \log(n))$，满足条件。
