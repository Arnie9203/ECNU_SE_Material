以下是一个C++的程序实现，用于判断淘金客能否到达终点以及在到达终点的前提下能够获得的最多金子价值：

```cpp
#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;

const int N = 110, INF = 0x3f3f3f3f;

int n, m;
int a[N][N], h[N][N];
int f[N][N];

int main()
{
    cin >> n >> m;

    //读入金子价值和高度
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> a[i][j];
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> h[i][j];

    //初始化f数组
    memset(f, -INF, sizeof f);
    f[1][1] = a[1][1];

    //动态规划
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
        {
            if(i > 1 && f[i-1][j] != -INF)
                f[i][j] = max(f[i][j], f[i-1][j] - abs(h[i][j] - h[i-1][j]) + a[i][j]);
            if(j > 1 && f[i][j-1] != -INF)
                f[i][j] = max(f[i][j], f[i][j-1] - abs(h[i][j] - h[i][j-1]) + a[i][j]);
        }

    if(f[n][m] == -INF)
        cout << "No" << endl;
    else
    {
        cout << "Yes" << endl;
        cout << f[n][m] << endl;
    }

    return 0;
}
```

该程序使用动态规划的思想，定义$f_{i,j}$为从起点到$(i,j)$位置能够获得的最多金子价值。对于每个位置$(i,j)$，分别考虑从上方和左方转移而来的情况，转移方程为：

$$f_{i,j}=\max\{f_{i-1,j}-|h_{i,j}-h_{i-1,j}|+a_{i,j},f_{i,j-1}-|h_{i,j}-h_{i,j-1}|+a_{i,j}\}$$

其中，$|h_{i,j}-h_{i-1,j}|$表示从$(i-1,j)$到$(i,j)$需要支付的电梯费用，$|h_{i,j}-h_{i,j-1}|$表示从$(i,j-1)$到$(i,j)$需要支付的电梯费用。转移过程中需要注意，只有当之前的金子数量足够支付电梯费用时，才可以进行转移。

最后，判断$f_{n,m}$是否为$-INF$，若是则输出"No"，否则输出"Yes"和$f_{n,m}$的值，即从起点到终点最终最多可以获得的金子价值。