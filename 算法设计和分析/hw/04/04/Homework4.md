# Homework4

> 陈黎明
>
> 10205101452

 1.**[Currency Exchange. CLRS 15.3-6] (25 points)**

Imagine that you wish to exchange one currency for another. You realize that instead of directly exchanging one currency for another, you might be better off making a series of trades through other currencies, winding up with the currency you want. Suppose that you can trade *n* different currencies, numbered 1,2, ..., *n*, where you start with currency 1 and wish to wind up with currency *n*. You are given, for each pair of currencies *i* and *j*, an exchange rate $r_{ij}$ , meaning that if you start with *d* units of currency *i*, you can trade for $d\cdot r_{ij}$units of currency *j*. A sequence of trades may entail a commission, which depends on the number of trades you make. Let $c_k$ be the commission that you are charged when you make *k* trades. Show that, if $c_k$= 0 for all k = 1,2, ..., n, then the problem of finding the best sequence of exchanges from currency 1 to currency *n* exhibits optimal substructure. Then show that if commissions $c_k$ are arbitrary values, then the problem of finding the best sequence of exchanges from currency 1 to currency *n* does not necessarily exhibit optimal substructure.

> Ans:
>
> 首先假设$c_k$总为0。设对一种货币k，是在从货币1到货币n的最优交易序列s中的一步，$p_k$表示该序列的前部分，表示把货币从第一种交换为第k种的子序列，$q_k$表示最优交易序列s的剩余部分。
>
> 证明：$p_k$表示从货币1到货币k的最优交易序列，$q_k$表示从货币k到货币n的最优交易序列。
>
> Proof:
>
> 假设$p_k$不是最优交易序列，而$q_k$是从k到n的最优交易序列。
>
> 设从1到k的最优交易序列为另一序列$p_k'$，则从货币1到n的总的最优交易序列为$p_k'q_k$。又因为从货币1到货币n的最优交换序列s,$s=p_kq_k$，总的最优交易序列$s$和$p_k'q_k$产生冲突，故假设不成立。
>
> 可知，$p_k$是从货币1到货币k的最优交易序列。对$q_k$同样可证，$q_k$表示从货币k到货币n的最优交易序列。
>
> ---
>
> 再假设佣金commission取任意值。假设n=6，$r_{12}=r_{23}=r_{34}=r_{45}=2$,$r_{13}=r_{35}=6$,其他$r_{ij}=100$。令$c_1=0,c_2=1,c_k=10(k>3)$。这种情况下的最佳兑换路径是1-3-5，总成本为$r_{13}+r_{35}+c_2=13$。
>
> 将货币1代换为货币3的最优兑换路径是：1-2-3，总成本为$r_{12}+r_{23}+c_2=5$.将货币3代换为货币5的最优兑换路径是：3-4-5，总成本为$r_{34}+r_{45}+c_2=5$.但是将这些最优解组合意味着整体要进行更多的交换次数，佣金会增大，总成本为$(r_{12}+r_{23})+(r_{34}+r_{45})+c_4=18$，最优子结构受到递归次数的限制，无法总是保持最优解。



2.**[MST with one smaller edge. CLRS 23.1-11] (25 points)** Given a graph G and a minimum spanning tree *T*, suppose that we decrease the weight of one of the edges not in *T*. Give an algorithm for fifinding the minimum spanning tree in the modifified graph. 

[We are expecting: pseudocode, time complexity analysis and an informal justifification that it is correct. Try to provide one algorithm with the smallest time complexity in your best.]

> Ans:
>
> 假设边$(u,v)$不在最小生成树 T 中, 减小$(u,v)$的权值后, 形成新的最小生成树 $T'$。
>
> 可能的情况：
>
> + $T'$包含$(u,v)$
> + $T'=T$ 
>
> 算法只需寻找 T 中 $u\rightarrow v$ 路径中权值最大的边 x,
>
> ​	如果该边权值大于 $(u,v)$, 则$ T'=T-x+(u,v).$
>
> ​	如果权值小于$(u,v)$, 则$T'=T$。
>
> 路径可用 DFS 算法求得, 从 u 开始 v 结束. 因为 T 是最小生成树, 所以路径唯一,。
>
> **时间复杂度O(V+E).**
>
> 伪代码：
>
> ```c
> //树采取邻接矩阵的方式存储,图无负边
> int visited[MAXN];//存储是否遍历过的点的数组标识位
> 
> int max=0;
> node maxFrom;
> node maxTo;
> //深搜图G
> DFS(Graph G,int i){
>   visited[i]=1;
>   for(int j=0;j<G->numVexs;j++){
>     if(g->arc[i][j]!=INITVALUE && !visited[j]){
>       if(max<arc[i][j]){
>         max=arc[i][j];
>         maxFrom=i;
>         maxTo=j;
>       }
>       DFS(G,j);//对未遍历的节点进行遍历
>     }
>   }
> }
> //更新，如果原树中最大权大于(u,v)，加入（u，v）去掉x；否则不变
> updateMiniSpanTree(Graph G){
>   DFS(G,u);
>   if(max>arc[u][v]){
>     add(u,v) to the tree;
>     delete(maxFrom,maxTo) from the tree;
>   }
> }
> ```
>
> 



3.**[Max-flow on graph with vertex capacities. CLRS 26.1-7] (25 points)** Suppose that, in addition to edge capacities, a flow network has vertex capacities. That is each vertex *v* has a limit $l(v)$ on how much flow can pass though. Show how to transform a flow network $G=(V,E)$ with vertex capacities into an equivalent flow network $G'=(V',E')$  without vertex capacities through adding the minimum number of vertices, such that a maximum flow in $G'$ has the same value as a maximum flow in *G*. How many vertices and edges does  $G'$  have?

[We are expecting: A paragraph of description on how to transform. In addition, please explain why the number of added vertices are minimum.]

> Ans：
>
> 首先将G中的每个顶点分成两个顶点$v_1,v_2$，两顶点之间的边表示顶点容量$l(v)$,v的所有入边都是$v_1$的入边，v的所有出边都是$v_2$的出边。
>
> 对于新的$G'=(V',E')$,容量函数$c'$:
>
> 对每一个$v\in V$,在$V'$中创建两个顶点$v_1,v_2$.在$E'$中创建一条边$(v_1,v_2)$,满足$c'(v_1,v_2)=l(v)$。
>
> 对于E中的每一条边$(u,v)$,在$E'$中建立一条边$(u_2,v_1)$，$c(u_2,v_1)=c(u,v)$.
>
> 令$s_1$和$t_2$为$G$的新的源点和目标点，可以看出$|V'|=2|V|,|E'|=|E|+|V|$
>
> ![IMG_DEB32504AD9E-1](Homework4.assets/IMG_DEB32504AD9E-1.jpeg)



4.**Transportation Networks. (25 points)** Given a set of $n$ cities, we would like to build a transportation system such that there is some path from any city to any other city. There are two ways to travel: by driving or by flying. Initially all of the cities are disconnected. It costs $c_{i,j}$ to build a road between city *i* and city *j*. It costs $a_i$ to build an airport in city *i*. For any two cities *i* and *j*, we can fly directly from *i* to *j* if there is an airport in both cities. Give an efficient algorithm for determining which roads and airports to build to minimize the cost of connecting the cities. Here, “connecting the cities” means that there should be some way to get from any city to any other. You algorithm should take as input the costs $C_{i,j}$and $a_i$, and return a list of roads and airports to build. It should run in time $O(n^2log(n))$.

[We are expecting: pseudocode and a short informal explanation of why it is correct. You may call any algorithm we have seen in class.]

> Ans：
>
> 为了在这些地方之间建造路和飞机场，建造方案可以分为两种：
>
> + 没有飞机场
> + 至少有一个飞机场
>
> 考虑不建造飞机场的情况，构造一个无向图，该图的节点为所有的n个城市，边为两个城市之间的道路，其权重与道路的建造成本$c_{ij}$相对应。构造这个图的最小生成树。通过最小生成树可以得出不建造飞机场的情况下最小的建造花费。
>
> 考虑至少建造一个飞机场的情况。为了模拟这个问题，首先建造一个与第一种情况相同的无向图，节点为n个城市，道路是边，其权重对应道路的建设成本。然后向图中添加一个额外的机场节点a，在每个城市和节点a之间添加一条权值为$a_i$的无向边，对这个新的图构造最小生成树。
>
> 为了找到道路和机场建设总体最低成本集合，比较第一种情况的MST和第二种情况的MST的最小值。对于MST中，两个城市节点i和j若有边，表示在城市i和j和之间建造一条道路；机场节点a和城市节点x若有边，表示在城市x建造一个机场。
>
> **证明：给定一组连接所有城市的道路和机场及代价，构造有机场和无机场两种情况的最小生成树。将道路和机场的建造情况映射到图的边集的映射是双射，由于对图的算法是返回最小成本生成树，所以对现实情况的道路和机场建造情况，返回的是正确的连接所有城市的道路和机场的最小成本集。**
>
> ```c
> Transportation:
> 	Graph cities=buildGraph(c);//建造只有城市的图,输入城市之间建造道路的代价数组c
> 	int price_no_airport=prim(cities,n);//prim算法构造没有机场的最小生成树，返回代价
> 	
>   Graph cities_airport=buildGraph(a,c);//建造有城市和至少一个机场的图，输入城市之间建造道路的代价数组c和在城市建造机场的代价数组a
> 	int price_airport=prim(cities_airport,n);//prim算法构造有机场的最小生成树，返回代价
> 	if(price_no_airport > price_airport){
>     //建造机场方案更节省费用
>     print(price_no_airport);//输出总花销
>     print(graph cities);//输出建造情况
>   }
> 	else{
>     //不建造机场方案更节省费用
>     print(price_airport);//输出总花销
>     print(graph cities_airport);//输出建造情况
>   }
> ```
>
> 
>
> 
>
> 