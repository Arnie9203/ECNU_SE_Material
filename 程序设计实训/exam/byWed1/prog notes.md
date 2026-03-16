`#include <bits/stdc++.h>`

##### `int printf(const char *format, ...)`

- **format** -- 这是字符串，包含了要被写入到标准输出 stdout 的文本。它可以包含嵌入的 format 标签，format 标签可被随后的附加参数中指定的值替换，并按需求进行格式化。format 标签属性是 `%[flags][width][.precision][length]specifier`，具体讲解如下：

| 格式字符 | 意义                                                         |
| :------- | :----------------------------------------------------------- |
| a, A     | 以十六进制形式输出浮点数(C99 新增)。实例 **printf("pi=%a\n", 3.14);** 输出 **pi=0x1.91eb86p+1**。 |
|          |                                                              |
| d        | 以十进制形式输出带符号整数(正数不输出符号)                   |
| o        | 以八进制形式输出无符号整数(不输出前缀0)                      |
| x,X      | 以十六进制形式输出无符号整数(不输出前缀Ox)                   |
| u        | 以十进制形式输出无符号整数                                   |
| f        | 以小数形式输出单、双精度实数                                 |
| e,E      | 以指数形式输出单、双精度实数                                 |
| g,G      | 以%f或%e中较短的输出宽度输出单、双精度实数                   |
| c        | 输出单个字符                                                 |
| s        | 输出字符串                                                   |
| p        | 输出指针地址                                                 |
| lu       | 32位无符号整数                                               |
| llu      | 64位无符号整数                                               |

| flags（标识） | 描述                                                         |
| :------------ | :----------------------------------------------------------- |
| -             | 在给定的字段宽度内左对齐，默认是右对齐（参见 width 子说明符）。 |
| +             | 强制在结果之前显示加号或减号（+ 或 -），即正数前面会显示 + 号。默认情况下，只有负数前面会显示一个 - 号。 |
| 空格          | 如果没有写入任何符号，则在该值前面插入一个空格。             |
| #             | 与 o、x 或 X 说明符一起使用时，非零值前面会分别显示 0、0x 或 0X。 与 e、E 和 f 一起使用时，会强制输出包含一个小数点，即使后边没有数字时也会显示小数点。默认情况下，如果后边没有数字时候，不会显示显示小数点。 与 g 或 G 一起使用时，结果与使用 e 或 E 时相同，但是尾部的零不会被移除。 |
| 0             | 在指定填充 padding 的数字左边放置零（0），而不是空格（参见 width 子说明符）。 |

| width（宽度） | 描述                                                         |
| :------------ | :----------------------------------------------------------- |
| (number)      | 要输出的字符的最小数目。如果输出的值短于该数，结果会用空格填充。如果输出的值长于该数，结果不会被截断。 |
| *             | 宽度在 format 字符串中未指定，但是会作为附加整数值参数放置于要被格式化的参数之前。 |

| .precision（精度） | 描述                                                         |
| :----------------- | :----------------------------------------------------------- |
| .number            | 对于整数说明符（d、i、o、u、x、X）：precision 指定了要写入的数字的最小位数。如果写入的值短于该数，结果会用前导零来填充。如果写入的值长于该数，结果不会被截断。精度为 0 意味着不写入任何字符。 对于 e、E 和 f 说明符：要在小数点后输出的小数位数。 对于 g 和 G 说明符：要输出的最大有效位数。 对于 s: 要输出的最大字符数。默认情况下，所有字符都会被输出，直到遇到末尾的空字符。 对于 c 类型：没有任何影响。 当未指定任何精度时，默认为 1。如果指定时不带有一个显式值，则假定为 0。 |
| .*                 | 精度在 format 字符串中未指定，但是会作为附加整数值参数放置于要被格式化的参数之前。 |

| length（长度） | 描述                                                         |
| :------------- | :----------------------------------------------------------- |
| h              | 参数被解释为短整型或无符号短整型（仅适用于整数说明符：i、d、o、u、x 和 X）。 |
| l              | 参数被解释为长整型或无符号长整型，适用于整数说明符（i、d、o、u、x 和 X）及说明符 c（表示一个宽字符）和 s（表示宽字符字符串）。 |
| L              | 参数被解释为长双精度型（仅适用于浮点数说明符：e、E、f、g 和 G）。 |

- **附加参数** -- 根据不同的 format 字符串，函数可能需要一系列的附加参数，每个参数包含了一个要被插入的值，替换了 format 参数中指定的每个 % 标签。参数的个数应与 % 标签的个数相同。

**返回值**

如果成功，则返回写入的字符总数，否则返回一个负数。



大整数的数位处理可以考虑输入成字符串形式。

计算精度考虑unsigned long long或double。

`res = ceil(sqrt(num));`

`cout << fixed << setprecision(3) << result << endl;`

注意declare之后有没有初始化/cin

`while(n--)`改变了n的值，如果后面还要用需要另搞一个变量

`cin.ignore()`之后再`getline()`



```c++
#include <iostream>
#include <string>

using namespace std;

int main() {
    int char_count = 0;  
    int line_count = 0;  
    int max_line_len = 0;  

    string line;
    while (getline(cin, line)) {  
        int len = line.length();
        char_count += len;

        if (len > max_line_len) {
            max_line_len = len;
        }

        if (line[len - 1] == '\r') {  
            char_count--;
        }

        line_count++;
    }

    cout << char_count << "," << line_count << "," << max_line_len << endl;

    return 0;
}

```

```c
#include <iostream>
#include <set>
using namespace std;

int main() {
    char order;
    cin >> order;
    set<int> s;
    int num;
    while (cin >> num) {
        s.insert(num);
    }
    if (order == 'A') {
        auto it = s.begin();
        while (it != s.end()) {
            cout << *it;
            it++;
            if (it != s.end()) {
                cout << " ";
            }
        }
    } else if (order == 'D') {
        auto it = s.rbegin();
        while (it != s.rend()) {
            cout << *it;
            it++;
            if (it != s.rend()) {
                cout << " ";
            }
        }
    }
    return 0;
}

```

```c
memcpy(c, b, m * sizeof(int));
string i2l = toLowerCase(i);
int min = 1e9;
sort(classrooms_available.begin(), classrooms_available.end(),
                 [](Classroom_rec a, Classroom_rec b) { return a.dis < b.dis; });
```

```c++
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

class Student {
    public:
        string id;
        string name;
        int course1 = 0, course2 = 0, course3 = 0;
        double avg = 0;
};

bool cmp(Student i, Student j) {
    if (i.avg == j.avg) return i.id < j.id;
    else return i.avg > j.avg;
}



int main() {
    int T;
    cin >> T;
    for (int i = 0; i < T; i++) {
        int n;
        cin >> n;
        vector<Student> studens(n);
        for (int j = 0; j < n; j++) {
            cin >> studens[j].id >> studens[j].name >> studens[j].course1
            >> studens[j].course2 >> studens[j].course3;
            studens[j].avg = (studens[j].course1 + studens[j].course2 + 
                                studens[j].course3) / 3;
        }
        sort(studens.begin(), studens.end(), cmp);
        cout << "case #" << i << ":" << endl;
        for (int j = 0; j < n; j++) {
            cout << studens[j].id << " "
            << studens[j].name << " "
            << studens[j].course1 << " "
            << studens[j].course2 << " "
            << studens[j].course3 << endl;
        }
    }
}
//注意按整数还是浮点数计算
```

```c++
#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <stdio.h>

using namespace std;

int main()
{
    int t; 
    string str, tmp;
    (cin >> t).get();
    for (int c = 0; c < t; c++)
    {
        getline(cin, str);
        for (auto &i : str)
            if (!isalpha(i)) i = ' ';
        stringstream ss(str);
        set<string> ans;
        while (ss >> tmp) ans.insert(tmp);
        auto x = ans.begin();
        cout << "case #" << c << ":\n" << *x;
        while (++x != ans.end())
            cout << ' ' << *x;
        cout << endl;
    }
}
```

```c++
#include <iostream>
#include <cmath>
#include <numeric>
#include <cstdint>
#include <algorithm>
using namespace std;

int main() {
    uint32_t t;
    cin >> t;
    for (uint32_t query = 0; query < t; ++query) {
        printf("case #%u:\n", query);
        uint32_t n;
        cin >> n;
        double nums[50];
        for (uint32_t i = 0; i < n; ++i) {
            cin >> nums[i];
        }
        sort(nums, nums + n);
        auto const passing_line = 0.5 / n;
        auto const overall =
            accumulate(nums, nums + n, 0.0, [](double accum, double num) { return accum + exp(num); });
        auto const threshold = log(overall * passing_line);
        auto r_ed = upper_bound(nums, nums + n, threshold);
        for (auto i = nums + n - 1; i >= r_ed; --i) {
            printf("%.2lf\n", *i);
        }
    }
}

```

```c++
#include<cstdio>
#include<iostream>
#include<algorithm>
#include<map>
#include<vector>
#include<string>
#include<cstring>
#include<cmath>
using namespace std;
struct AP
{
    int x;
    int y;
    int com;
} a[10008];
bool compare(AP a,AP b)
{
    if(a.com!=b.com)
        return a.com<b.com;
    else if(a.x!=b.x)
        return a.x<b.x;
    else return a.y<b.y;
}
int main()
{
    vector<int>vec1;
    for(int i=2; i<=10010; i++)
    {
        vector<int>::iterator it;
        int flag=1;
        for(it=vec1.begin(); it!=vec1.end()&&(*it)<=sqrt(i); it++)
            if(i%(*it)==0)
            {
                flag=0;
                break;
            }
        if(flag)
            vec1.push_back(i);
    }
    int N,temp=0;
    cin>>N;
    while(N--)
    {
        printf("case #%d:\n",temp++);
        int n;
        cin>>n;
        for(int i=0; i<n; i++)
        {
            cin>>a[i].x>>a[i].y;
            vector<int>::iterator it1,it2;
            it1=lower_bound(vec1.begin(),vec1.end(),a[i].x);
            it2=upper_bound(vec1.begin(),vec1.end(),a[i].y);
            a[i].com=it2-it1;
        }
        sort(a,a+n,compare);
        for(int i=0; i<n; i++)
            cout<<a[i].x<<' '<<a[i].y<<endl;
    }
    return 0;
}

```

```c++
 for (int i = 0; i < files.size(); i++) {
        cout << files[i].time << " ";
        cout << setw(16) << right << files[i].size << " ";   
        cout << files[i].name << endl;
    }
```

```c++
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// 由于要比较首位数字，而对整型取得首位数字不方便，所以我使用 string。
// 但这样有一个问题，负数的第一个字符是 '-'，所以要特别对待。
int main() {
    using namespace std;
    uint32_t t; cin >> t;
    for (uint32_t query = 0; query < t; ++query) {
        printf("case #%u:\n", query);
        uint32_t n; cin >> n;
        // 这个特别判断被我移到下面了，大家自行取舍吧。
        // if (n == 0) {
        //     putchar('\n');
        //     continue;
        // }
        vector<string> nums(n);
        for (auto &i : nums) {
            cin >> i;
        }
        sort(nums.begin(), nums.end(), [](string const& a, string const& b) {
            auto ach = a[0] == '-' ? a[1] : a[0];
            auto bch = b[0] == '-' ? b[1] : b[0];
            if (ach == bch) {
                // 偷懒的写法。如果真的要效率应该写个更高效的，或者至少
                // 记录下来对应的数字而不是每次比较都算一遍。
                // `stoull` means "string to unsigned long long".
                return stoll(a) < stoll(b);
            } else {
                return ach > bch;
            }
        });
        if (n != 0) {
            printf("%s", nums[0].data());
            for (uint32_t i = 1, sz = nums.size(); i != sz; ++i) {
                printf(" %s", nums[i].data());
            }
        }
        putchar('\n');
    }
// 这题就是处理long long要稳一点就好勒~
```

```c++
using namespace std;
int n_card[1005];
priority_queue que[1005];
int main()
{
int n,m;
cin >> n >> m;
for(int i = 1;i <= n;i = i + 1)
{
cin >> n_card[i];
}
for(int i = 1;i <= m;i = i + 1)
{
int x,y;
cin >> x >> y;
que[x].push(y);
}
int sum = 0;
for(int i = 1;i <= n;i = i + 1)
{
if(!que[i].empty())//队列为空则说明这种类型的闪卡卖不出去
sum = sum + que[i].top() * n_card[i];
}
cout << sum << endl;
}
```

```c
#include <iostream>
#include <algorithm>
#include <cstdio>
#define MAXN 10009
using namespace std;
typedef long long ll;

struct my_sort
{
    ll num;  // 输入的数
    int cnt;  // '1'的个数
};
bool cmp(my_sort p1, my_sort p2)//  sort 
{
    return (p1.cnt == p2.cnt) ? p1.num < p2.num : p1.cnt > p2.cnt;
}
int q_cmp(const void* a, const void* b)//  qsort
{
    struct my_sort d1,d2;
    d1=*((struct my_sort *)a);
    d2=*((struct my_sort *)b);
    if(d2.cnt!=d1.cnt)  
         return d2.cnt-d1.cnt;
    else
    {    
        if(d1.num>d2.num) return 1;
        else return -1;
    }
}
int main()
{
    int T, i, j, N;
    cin >> T;
    for(i = 0; i < T; ++i)
    {
        my_sort S[MAXN];
        cin >> N;
        for(j = 0; j < N; ++j)
        {
            cin >> S[j].num;
            S[j].cnt = 0;
            ll and_num = 1, k = 0;
            while (k < 64)   
            {
                if(S[j].num & and_num) S[j].cnt++;
                and_num = and_num << 1;
                k++;
            }
        }
        sort(S, S+N, cmp);
        // qsort(S, N, sizeof(S[0]), q_cmp);
        printf("case #%d:\n", i);
        for(j = 0; j < N; ++j)
            cout << S[j].num << ((j == N - 1) ? '\n' : ' ');
    }
    return 0;
}
```

```c++
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <vector>


using namespace std;

bool cmp(const pair<string, int> & a, const pair<string, int> & b) {
    if (a.second != b.second) return a.second < b.second;
    return a.first < b.first;
}

int main() {
    int n;
    cin >> n;
    unordered_map<string, int> count;
    cin.ignore();
    while (n--) {
        string s;
        getline(cin, s);
        count[s]++;
    }
    vector<pair<string, int> > vec(count.begin(), count.end());

    sort(vec.begin(), vec.end(), cmp);

    for (const auto& frag: vec) {
        cout << frag.first << endl;
    }
}
```

```c++
string t_usr = tmp.substr(0, pos);
string t_host = tmp.substr(pos + 1, tmp.size());
```

```c++
#include <bits/stdc++.h>
const int MAX_K = 11;
const int MAX_N = 201;
using namespace std;
typedef struct _Tset {
 int order, sum;
 double klx;
 double label[MAX_K];
}Tset;
int cmp(const void* a, const void* b) {
 if (fabs(((Tset*)a)->klx - ((Tset*)b)->klx) < 1e-7)
  return ((Tset*)a)->order - ((Tset*)b)->order < 0 ? -1 : 1;
 else
  return ((Tset*)a)->klx - ((Tset*)b)->klx < 0 ? -1 : 1;
}
double KL(Tset* x, Tset* y, int k) { 
 double kld = 0.0; 
 for (int j = 0; j < k; j++)
  kld += x->label[j] / x->sum * log(x->label[j] / x->sum * y->sum / y->label[j]);
 return kld;
}
void solve()
{
 int K, N;
 int i, j;
 int t;
 Tset trials[MAX_N];
 scanf("%d %d", &K, &N);  double frac_k = 1.0 / K;
 for (i = 0; i <= N; i++) { 
  trials[i].order = i;
  trials[i].sum = 1;
  for (j = 0; j < K; j++) {
   scanf("%d", &t);  trials[i].label[j] = t + frac_k;
   trials[i].sum += t; 
   trials[i].klx = KL(trials, trials + i, K); 
  }
 }
 qsort(trials + 1, N, sizeof(Tset), cmp);
 for (i = 1; i <= N; i++)
  printf("%d %.4f\n", trials[i].order, fabs(trials[i].klx));
}
int main()
{
 int i, t;
 cin >> t;
 for (i = 0; i < t; i++)
 {
  cout << "case #" << i << ":" << endl;
  solve();
 }
 return 0;
}
```

鸡兔同笼问题需要考虑数据算出来不是整数的情况。

```c++
void solve()
{
    int n;
    cin >> n;
    int a[101][101];
    memset(a, 0, sizeof(a));
    int c = 1, x = 0, y = 0;
    while(c < n * n)
    {
        while(x < n - 1 && a[y][x + 1] == 0)
            a[y][x++] = c++;
        while(y < n - 1 && a[y + 1][x] == 0)
            a[y++][x] = c++;
        while(x > 0 && a[y][x - 1] == 0)
            a[y][x--] = c++;
        while(y > 0 && a[y - 1][x] == 0)
            a[y--][x] = c++;
    }
    a[y][x] = c;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
            cout << a[i][j] << ' ';
        cout << endl;
    }
    return;
}
```

**最长的等差数列**

###### 3239. 最长的等差数列

```c++
#include <iostream>
#include <string>
using namespace std;

void solve() {
    string str;
    cin >> str;
    for (int i = 1; i < str.size(); ++i) {
        while (str[i] < str[i - 1]) {
            for (int j = i; j < str.size(); ++j)
                str[j] = '9'; // 后面的置9。
            while (--str[--i] < '0')
                str[i] = '9'; // 退位。
        }
    }
    printf("%s\n", str.substr(str.find_first_not_of('0')).data());
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; ++i) {
        printf("case #%d:\n", i);
        solve();
    }
}
```

**1112. 多次函数**

```c
#include <stdio.h>
#include <string.h>
int main()
{
    char F[40], dot[41][41];
    int check=0;
    check=scanf("%s",F);
    while(check!=EOF)
    {
        int i, j, sig=1, l=strlen(F), a3=0, a2=0, a1=0, a0=0, num=1;
        for(i=0; i<41; i++)//画坐标系
            for(j=0; j<41; j++)
            {
                if(i==20)
                {
                    if(j==20) dot[i][j]='+';
                    else if(j==40) dot[i][j]='>';
                    else dot[i][j]='-';
                }
                else if(j==20)
                {
                    if(i==0) dot[i][j]='^';
                    else if(i==20) dot[i][j]='+';
                    else dot[i][j]='|';
                }
                else dot[i][j]='.';
            }
        for(i=5; i<l;)   //读函数（参考 2.一元多项式乘法的评论区）
        {
            if(F[i]=='-') {sig=-1; num*=-1; i++;}
            else if(F[i]=='+') {sig=1; i++;}
            else if(F[i]=='x')
            {
                if(F[++i]=='^')
                {
                    i++;
                    if(F[i]=='3') {a3=num; a0=0; i++;}
                    else if(F[i]=='2') {a2=num; a0=0; i++;}
                }
                else {a1=num; a0=0;}
            }
            else
            {
                num=F[i++]-'0';
                if(F[i]>='0'&&F[i]<='9')
                {
                    num*=10;
                    num+=F[i]-'0';
                    i++;
                }
                num*=sig;
                a0=num;
            }
        }
        for(i=-20; i<21; i++)
        {
            num=a3*i*i*i+a2*i*i+a1*i+a0;
            if(num>-21 && num<21) dot[20-num][i+20]='*';
        }
        for(i=0; i<41; i++)
        {
            for(j=0; j<41; j++) printf("%c",dot[i][j]);
            printf("\n");
        }
        check=scanf("%s",F);
        if(check!=EOF) printf("\n");
        else break;
    }
    return 0;
}
```

```c
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

void generateCombinations(string& str, vector<char>& temp, vector<string>& result, int start) {
    // base case: when all characters have been considered
    if (start == str.size()) {
        string s(temp.begin(), temp.end());
        result.push_back(s);
        return;
    }
    
    // include current character
    temp.push_back(str[start]);
    generateCombinations(str, temp, result, start+1);
    temp.pop_back();
    
    // exclude current character
    generateCombinations(str, temp, result, start+1);
}


void solve() {
    string str;
    getline(cin, str);
    sort(str.begin(), str.end()); 
    string str_modified = "";
    for (int i = 0; i < str.length(); i++) {
        if (i == 0 || str[i] != str[i-1]) {
            str_modified += str[i];
        }
    }
    vector<char> temp;
    vector<string> result;
    
    generateCombinations(str_modified, temp, result, 0);

    sort(result.begin(), result.end());
    
    // print all combinations in dictionary order
    for (int i = 1; i < result.size(); i++) {
        cout << result[i] << endl;
    }

}

int main() {
    int T;
    cin >> T;
    cin.ignore();
    for (int i = 0; i < T; i++) {
        cout << "case #" << i << ":" << endl;
        solve();   
    }
}


```

该枚举的时候先枚举

**1118. 4个值的和为0（Ⅱ）**

```c++
#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
typedef pair<int, int> P;
vector<P>ans[200001];
int main()
{
    ios::sync_with_stdio(false);
    int a[1001], n, s, cnt = 0;
    cin >> n >> s;
    for (int i = 0; i < n; i++)
        cin >> a[i];
    sort(a, a + n);
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            ans[a[i] + a[j]].push_back({ i,j });
    for (int i = 0; i<n - 1; i++)
        for (int j = i + 1; j < n; j++)
        {
            int x = s - a[i] - a[j];
            if (x <= 0)
                continue;
            cnt += ans[x].end() - lower_bound(begin(ans[x]), end(ans[x]), P(j, n));//所有数下标小于n
                                                                                   //由于pair排序规则是先比第一个，第一个相同再比第二个
                                                                                   //所以此lower_bound返回第一个大于等于P(j,n)的元素，可保证下标不重复
        }
    cout << cnt << endl;
}
```

```c++
#include <iostream>
#include <algorithm>
using namespace std;

const long long N = 10010;

long long n, m;
long long a[N], preSum[N], subSum[N * (N + 1) / 2];

long long getSum(long long l, long long r)  // 计算 subSum 数组中下标 l 到 r 的元素之和
{
    return preSum[r] - preSum[l - 1];
}

int main()
{
    long long T;
    cin >> T;

    for (long long i = 0; i < T; i++)
    {
        cin >> n >> m;

        for (long long j = 1; j <= n; j++)
        {
            cin >> a[j];
            preSum[j] = preSum[j - 1] + a[j];  // 计算前缀和数组 preSum
        }

        long long index = 0;
        for (long long len = 1; len <= n; len++)  // 枚举子数组长度
        {
            for (long long i = 1; i + len - 1 <= n; i++)  // 枚举子数组起点
            {
                long long j = i + len - 1;  // 子数组终点
                subSum[++index] = getSum(i, j);  // 计算子数组和并加入 subSum 数组
            }
        }

        sort(subSum + 1, subSum + index + 1);  // 对 subSum 数组进行排序

        cout << "case #" << i << ":" << endl;
        for (long long k = 0; k < m; k++)
        {
            long long l, r;
            cin >> l >> r;
            long long sum = 0;
            for (long long i = l; i <= r; i++)  // 计算 subSum 数组中下标 l 到 r 的元素之和
            {
                sum += subSum[i];
            }
            cout << sum << endl;
        }
    }

    return 0;
}

```

```c++
#include <stdio.h>
#include <string.h>
const int N = 111;
int dx[N] = {0},dy[N] = {0};
char order[N];
//***********************************************
int walk(int ab,int dxy,int dis_xy)//对于一次循环里的每一个状态，计算ab能否到达这一状态，第几次循环到达
{
    if(dis_xy > 0 && ab >= dxy && (ab - dxy) % dis_xy == 0)
        return (ab - dxy) / dis_xy;//等于0代表第一次循环就到达
    else if(dis_xy < 0 && ab <= dxy && (ab - dxy) % dis_xy == 0)
        return (ab - dxy) / dis_xy;//等于0代表第一次循环就到达
    else if(dis_xy == 0 && ab == dxy)
        return -2;//-2表示每次都可到达
    else
        return -1;//-1表示无法到达
}

/**********************************************/
int main(void)
{
    scanf("%s",order);
    int len=strlen(order);
    dx[0] = 0;
    dy[0] = 0;
    for(int i = 1; i <= len; i++)   //dx，dy的数量比order数加1
    {                               //遍历一次循环里能到达的状态
        dx[i] = dx[i-1];
        dy[i] = dy[i-1];
        switch(order[i-1])
        {
        case 'U':
            dy[i]++;
            break;
        case 'D':
            dy[i]--;
            break;
        case 'L':
            dx[i]--;
            break;
        case 'R':
            dx[i]++;
            break;
        }
    }
    int dis_x = dx[len];
    int dis_y = dy[len];
    //初始化完成


    int __;
    scanf("%d",&__);
    for(int _ = 0,a,b; _<__; _++) //OJ里单纯用来记问题数的量可以用下划线
    {                             //公司里不行，不然会被打 :)
        scanf("%d %d",&a,&b);
        //输入问题

        int ans = 0;
        for(int i = 0;i <= len; i++)
        {
            ans = 0;
            int can_reach_a = walk(a,dx[i],dis_x);
            int can_reach_b = walk(b,dy[i],dis_y);
            if(can_reach_a == -1 || can_reach_b == -1)//-1表示无法到达
                ans = 0;
            else if(can_reach_a == can_reach_b)//表示在相同次循环到达
                ans = 1;
            else
                ans = 0;//表示在不同次循环到达
            if(ans)
                break;
        }
        if(ans)
            printf("Yes\n");
        else
            printf("No\n");
    }
    return 0;
}
```

```c++
#include<string>
#include<iostream>
#include<algorithm>
using namespace std;
string x[3] = { "A","B","C" };
int Delete(string&str)
{
    int x=0;//消除字符个数
    bool sign = 0;
    for(int i=0;str.size()>0&&i<str.size()-1;i++)
        if (str[i] == str[i + 1])
        {
            x++; int y = 1;
            for (int j = i; j < str.size() - 1; j++)
            if (str[j] == str[j + 1])
                x++,y++;
            else
                break;
            str.erase(i, y);
            sign = 1;
            i--;//从这个地方继续检查
        }
    if (sign)//如果有消除过继续消除
        return x + Delete(str);
    else//没有消除过代表字符串不能再消除了
        return x;
}
int main()
{
    int t;
    cin >> t;
    for (int c = 0; c < t; c++)
    {
        string s;
        cin >> s; int ans = 0;
        for(int i=0;i<s.size();i++)
            for (int j =0; j < 3; j++)
            {
                string tmp(s); tmp.insert(i,x[j]);
                ans=max(ans,Delete(tmp));
            }
        cout << "case #" << c << ":\n" << ans << endl;
    }
}
```

## **1052**



对每组测试数据，在一行中输出表示不包含 **“101”**子串的字符串的个数。

```c++
// f(n)=f(n-1)+(f(n-1)-f(n-2)+f(n-3))
#include <iostream>

using namespace std;

int main() {
    int m, n[21];
    n[1] = 2;
    n[2] = 4;
    n[3] = 7;
    for (int i = 4; i < 21; i++) {
        n[i] = 2 * n[i - 1] - n[i - 2] + n[i - 3];
    }
    while (cin >> m) {
        if (m == -1) break;
        cout << n[m] << endl;
    }

}
```

```c++
#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>

using namespace std;

using pairci = pair<char, int>;
using ull = unsigned long long;

struct comp {
    bool operator()(const pairci& lhs, const pairci& rhs) {
        return lhs.second < rhs.second;
    }
};

int main() {
    string str;
    cin >> str;

    unordered_map<char, int> hashmap;
    for (auto const& ch : str) ++hashmap[tolower(ch)];

    priority_queue<pairci, vector<pairci>, comp> queue(hashmap.begin(), hashmap.end());

    ull res = 0, val = 26;
    while (!queue.empty()) {
        auto const& p = queue.top();
        res += p.second * val--;
        queue.pop();
    }

    cout << res << endl;
}
```

将一个正整数拆分为成 2 的幂的和

```c++
#include <iostream>
#include <algorithm>

using namespace std;
using LL = long long;
const int mod = 1000000000;
const int maxn = 1000001;
LL dp[maxn];

int main() {
    int n;
    int num;
    cin >> num;
    for (int k = 0; k < num; k++) {
        cin >> n;
        fill(dp, dp + maxn, 0);
        dp[1] = 1;
        for (int i = 2; i <= n; ++i) {
            if (i & 1) {
                dp[i] = dp[i - 1];
            } else {
                dp[i] = (dp[i - 1] + dp[i >> 1]) % mod;
            }
        }
        cout << "case #" << k << ":" << endl;
        cout << dp[n] % mod << endl;
    }
    return 0;
}
```

**完全加括号的矩阵连乘积**

```c++
#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f;
int main()
{
    int t;
    cin >> t;
    while (t--){
        ll dp[101][101];
        memset(dp, INF, sizeof(dp));
        int n;
        cin >> n;
        struct Node{
            int x, y;
        } stu[n];
        for (int i = 0; i < n; i++) cin >> stu[i].x >> stu[i].y;
        for (int i = 0; i < n; i++) dp[i][i] = 0;
        for (int len = 1;len < n; len++){
            for (int i = 0; i + len < n; i++){
                int j = i + len;
                for(int k = i; k < j; k++){
                    dp[i][j]=min(dp[i][j], dp[i][k] + dp[k+1][j] + stu[i].x * stu[k].y * stu[j].y);
                }
            }
        }
        cout << dp[0][n - 1] << endl;
    }
}

```

**0-1背包问题**

```c++
#include <iostream>
#include <algorithm>
using namespace std;

int bag[21][100001];

int w[21];
int p[21];

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, M;
        cin >> n >> M;
        for (int i = 1; i <= n; ++i)
            cin >> w[i] >> p[i];
        for (int k = 1; k <= n; ++k)
        {
            for (int cap = 1; cap <= M; ++cap)
            {
                if (w[k] > cap)
                {
                    //第k件太重
                    bag[k][cap] = bag[k - 1][cap];
                }
                else
                {
                    //装或不装
                    bag[k][cap] = max(bag[k - 1][cap - w[k]] + p[k], bag[k - 1][cap]);
                }
            }
        }
        cout << bag[n][M] << endl;
    }
    return 0;
}
```

**1263. 徒弟的下山之路**

```c++
#include <iostream>
#include <queue>

using namespace std;

typedef long long ll;

int mapping[1005][1005], dp[1005][1005];
int directX[5] = {0, 0, 1, 1};
int directY[5] = {-1, 1, 0, 1};
struct point {
    int x, y, time;
} p;

int main() {
    int n, i, j;
    cin >> n;
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= i; j++) {
            cin >> mapping[i][j];
        }
    }

    p.x = p.y = 1;
    p.time = dp[1][1] = mapping[1][1];

    queue<point> que;
    que.push(p);
    while (!que.empty()) {
        p = que.front();
        que.pop();
        if (p.time > dp[p.x][p.y]) continue;
        for (i = 0; i < 4; i++) {
            p.x += directX[i];
            p.y += directY[i];
            p.time += mapping[p.x][p.y];
            if (mapping[p.x][p.y] && (dp[p.x][p.y] > p.time || !dp[p.x][p.y])) {
                que.push(p);
                dp[p.x][p.y] = p.time;
            }
            p.time -= mapping[p.x][p.y];
            p.x -= directX[i];
            p.y -= directY[i];
        }
    }
    cout << dp[n][1] << endl;
    return 0;
}
```

**1262. 记忆碎片**

```c++
#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>

using namespace std;

typedef struct _seg {
    int hd;
    int tl;
} seg;

bool cmp (seg i, seg j) {
    if (i.hd != j.hd) return i.hd < j.hd;
    return i.tl < j.tl;
}

int main() {
    int n;
    cin >> n;
    vector<seg> pds;
    while (n--) {
        seg tmp;
        cin >> tmp.hd;
        cin >> tmp.tl;
        pds.push_back(tmp);
    }
    sort(pds.begin(), pds.end(), cmp);
    int res = 0;
    int head = pds[0].hd , tail = pds[0].tl;
    if (pds.size() == 1) {
        cout << pds[0].tl - pds[0].hd + 1 << endl;
    }
    for (int i = 1; i < pds.size(); i++) {
        if (pds[i].hd <= tail) {
            tail = max(tail, pds[i].tl);
        } else {
            res += (tail - head + 1);
            head = pds[i].hd;
            tail = pds[i].tl;
        }
    }
    res += (tail - head + 1);
    cout << res << endl;
    return 0;
}
```

**1263. 徒弟的下山之路**

```c++
#include <iostream>
#include <queue>

using namespace std;

typedef long long ll;

int mapping[1005][1005], dp[1005][1005];
int directX[5] = {0, 0, 1, 1};
int directY[5] = {-1, 1, 0, 1};
struct point {
    int x, y, time;
} p;

int main() {
    int n, i, j;
    cin >> n;
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= i; j++) {
            cin >> mapping[i][j];
        }
    }

    p.x = p.y = 1;
    p.time = dp[1][1] = mapping[1][1];

    queue<point> que;
    que.push(p);
    while (!que.empty()) {
        p = que.front();
        que.pop();
        if (p.time > dp[p.x][p.y]) continue;
        for (i = 0; i < 4; i++) {
            p.x += directX[i];
            p.y += directY[i];
            p.time += mapping[p.x][p.y];
            if (mapping[p.x][p.y] && (dp[p.x][p.y] > p.time || !dp[p.x][p.y])) {
                que.push(p);
                dp[p.x][p.y] = p.time;
            }
            p.time -= mapping[p.x][p.y];
            p.x -= directX[i];
            p.y -= directY[i];
        }
    }
    cout << dp[n][1] << endl;
    return 0;
}
```

**1253. 构造字典序最小字符串**

```c++
while (i <= j) {
            bool left = false;
            for (int k = 0; i + k <= j - k; ++k) {
                if (s[i + k] < s[j - k]) {
                    left = true;
                    break;
                } else if (s[i + k] > s[j - k]) {
                    left = false;
                    break;
                }
            }
            if (left) {
                t += s[i++];
            } else {
                t += s[j--];
            }
        }
```

```c++
int inf = 1e9;
    int minprice = inf, maxprofit = 0;
    for (int price: prices) {
        maxprofit = max(maxprofit, price - minprice);
        minprice = min(price, minprice);
    }
```

**1248. 华师大卫星照片**

```c++
#include<iostream>
#include<queue>
using namespace std;
const int M = 1000;
int x[4]={0,0,1,-1};
int y[4]={1,-1,0,0};
bool visit[M][M]={false};
char s[100][100];
int h,w;
struct g
{
	int x;
	int y;
	int len;
}G;
bool text(int a,int b)
{
	if(a<0||b<0||a>=h||b>=w||visit[a][b]==true||s[a][b]=='.')
	return false;
	return true;
}
int bfs(int a,int b)
{
	visit[a][b]=true;
	G.x=a,G.y=b;
    int ans=0;
	queue<g>q;
	q.push(G);
	while(!q.empty())
	{
		ans++;
		g f = q.front();
		q.pop();
		for(int i = 0; i < 4;i++)
		{
			int X=f.x+x[i];
			int Y=f.y+y[i];
			if(text(X,Y))
			{
				g t;
				t.x=X;
				t.y=Y;
				q.push(t);
				visit[X][Y]=true;
			}
		}
	}
	return ans;
}
int main()
{
	cin>>w>>h;
	for(int i = 0;i < h; i++)
	for(int j = 0; j < w; j++)
	cin>>s[i][j];
	int Max=0;
	for(int i =0; i<h; i++)
	{
		for(int j = 0; j < w; j++)
		{
			if(s[i][j]=='*'&&visit[i][j]==false)
			{
				Max=max(Max,bfs(i,j));
			}
		}
	}
	cout<<Max;
	return 0; 
} 
```

**1245. 零食**(优先队列)

```c++
#include <iostream>
#include <queue>

using namespace std;

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        cout << "case #" << i << ":\n";
        int n;
        cin >> n;
        priority_queue<int, vector<int>, greater<int> > snacks;
        for (int j = 0; j < n; j++) {
            char order;
            cin >> order;
            if (order == 'B') {
                int p;
                cin >> p;
                snacks.push(p);
            } else {
                cout << snacks.top() << endl;
                snacks.pop();
            }
        }
    }
}
```

```c++
if (mp.find(tmp) == mp.end()) {
            mp[tmp] = 1;
        } else {
            mp[tmp]++;
        }
```

```c++
#include <iostream>
#include <algorithm>
#include <set>
using namespace std;
void print(set<int>& s)
{
    cout<<"{";
    if (s.size()==0)
        cout<<"}"<<endl;
    else
       {
        auto it = s.begin();
        int i=0;
        for (;i<s.size()-1;++it,++i)
            cout<<*it<<",";
        cout<<*it<<"}"<<endl;
       }
}
int main()
{
    int n1,n2,tmp;
    set<int> x,y,a,b,c;
    cin>>n1>>n2;
    int i,j;
    for (i=0;i<n1;++i)
    {
        cin>>tmp;
        x.insert(tmp);
    }
    for (i=0;i<n2;++i)
    {
        cin>>tmp;
        y.insert(tmp);
    }
    set_intersection(x.begin(),x.end(),y.begin(),y.end(),inserter(a,a.end()));
    set_union(x.begin(),x.end(),y.begin(),y.end(),inserter(b,b.end()));
    set_difference(x.begin(),x.end(),y.begin(),y.end(),inserter(c,c.end()));
    print(a);
    print(b);
    print(c);
}
```

`stdlib.h` 中的函数 `atof` 把一个字符串转换成一个浮点数。

**1236. 一元多项式乘法**

```c++
#include <stdio.h>
#include <string.h>
int main(void)
{
    char s1[120], s2[120];
    while((scanf("%s %s",s1,s2))!=EOF)
    {
        int time[101]={0}, n1[51]={0}, n2[51]={0}, i, coe, exp, pro, sig;//coe：系数，exp：次数，pro：进程，sig：符号
        int m=strlen(s1), n=strlen(s2);
        //读第一个多项式
        for(i=0, coe=0, exp=1, pro=0, sig=1; i<m; i++)
        {
            if(s1[i]=='x'&&pro!=0) {n1[0]=0; n1[1]=coe; pro=1;}//进程1，计算x的次数
            else if(s1[i]=='x'&&pro==0)
            {
                if(s1[i+1]=='^') {coe=1*sig; pro=1;}
                else {coe=1*sig; n1[1]=coe; pro=1;}
            }
            else if(s1[i]=='^') continue; 
            else if(pro!=1&&s1[i]=='+') {sig=1;}//加法
            else if(pro==1&&s1[i]=='+') {pro=0;sig=1;}
            else if(pro!=1&&s1[i]=='-') {sig=-1;}//减法
            else if(pro==1&&s1[i]=='-') {pro=0;sig=-1;}
            else if(pro==1)
            {
                exp=0;
                while(s1[i]>='0'&&s1[i]<='9')
                {
                    exp+=s1[i]-'0';
                    if(s1[i+1]>='0'&&s1[i+1]<='9'){exp*=10;i++;}
                    else break;
                }
                n1[exp]=coe;
                n1[1]=0;
                n1[0]=0;
            }
            else if(pro==0)//进程0，计算x的系数
            {
                coe=0;
                while(s1[i]>='0'&&s1[i]<='9')
                {
                    coe+=s1[i]-'0';
                    if(s1[i+1]>='0'&&s1[i+1]<='9'){coe*=10;i++;}
                    else break;
                }
                coe*=sig;
                n1[0]=coe;//暂时存储到0次项
                pro=2;//进程2，读取x
            }
        }
        //以下读第二个多项式
        for(i=0, coe=0, exp=1, pro=0, sig=1; i<n; i++)
        {
            if(s2[i]=='x'&&pro!=0) {n2[0]=0; n2[1]=coe; pro=1;}//进程1，计算x的次数
            else if(s2[i]=='x'&&pro==0)
            {
                if(s2[i+1]=='^') {coe=1*sig; pro=1;}
                else {coe=1*sig; n2[1]=coe; pro=1;}
            }
            else if(s2[i]=='^') continue;
            else if(pro!=1&&s2[i]=='+') {sig=1;}//加法
            else if(pro==1&&s2[i]=='+') {pro=0;sig=1;}
            else if(pro!=1&&s2[i]=='-') {sig=-1;}//减法
            else if(pro==1&&s2[i]=='-') {pro=0;sig=-1;}
            else if(pro==1)
            {
                exp=0;
                while(s2[i]>='0'&&s2[i]<='9')
                {
                    exp+=s2[i]-'0';
                    if(s2[i+1]>='0'&&s2[i+1]<='9'){exp*=10;i++;}
                    else break;
                }
                n2[exp]=coe;
                n2[1]=0;
                n2[0]=0;
            }
            else if(pro==0)//进程0，计算x的系数
            {
                coe=0;
                while(s2[i]>='0'&&s2[i]<='9')
                {
                    coe+=s2[i]-'0';
                    if(s2[i+1]>='0'&&s2[i+1]<='9'){coe*=10;i++;}
                    else break;
                }
                coe*=sig;
                n2[0]=coe;//暂时存储到0次项
                pro=2;//进程2，读取x
            }
        }
        //以下计算结果多项式的系数
        int j, ans[101], cnt=0;
        for(i=0; i<51; i++)
            for(j=0; j<51; j++)
                time[i+j]+=n1[i]*n2[j];
        for(i=100; i>=0; i--)
            if(time[i])
                ans[cnt++]=time[i];
        for(i=0; i<cnt-1; i++)
            printf("%d ",ans[i]);
        printf("%d\n",ans[i]);
    }
    return 0;
}
```

**1231. 四元一次方程**

```c++
#include <iostream>

using namespace std;

int dp[1111];



int main() {
    int n, t;
    dp[0] = 1;
    int type[4] = {1, 2, 3, 4};
    for (int i = 0; i < 4; i++) {
        for (int j = type[i]; j <= 1000; j++) {
            dp[j] += dp[j - type[i]];
        }
    }
    cin >> t;
    while (t--) {
        cin >> n;
        cout << dp[n] << endl;
    }
}
```

**1216. 十进制数列项**

```c++
#include<bits/stdc++.h>
using namespace std;
int t,n,c;
int main()
{
    cin>>t;
    string str;
    for(c=0;c<t;c++)
    {
        cin>>str;
        if(is_sorted(str.begin(),str.end(),greater<char>()))str="0"+str;
        next_permutation(str.begin(),str.end());
        printf("case #%d:\n%s\n",c,str.c_str());
    }
}
```

**1210. 八进制小数**

```c++
#include <iostream>
#include <string.h>
#include <stdio.h>
using namespace std;
char str1[1010], temp[1010];
int main()
{
    int t, m;
    scanf("%d", &t);
    for (m = 0; m < t; m++) {
        scanf("%s", str1);
            memset(temp, 0, sizeof(temp));
            int num, tmp, k = 0, length = strlen(str1);
            int j;
            for (int i = length - 1; i > 1; i--)
            {
                num = str1[i] - '0';
                for (j = 0; j < k || num != 0; j++)
                {
                    int z;
                    if (j < k)
                        z = temp[j] - '0';
                    else
                        z = 0;
                    tmp = num * 10 + z;
                    temp[j] = tmp / 8 + '0';
                    num = tmp % 8;
                }
                k = j;
            }
            printf("case #%d:\n0.%s\n", m, temp);
        
    }
    return 0;
}
```

```C++
if (n.find('.') != string::npos) {
            double a;
            is >> a;
            auto *p = (u_int8_t *) &a;
            for (int i = 0; i < 8; ++i) {
                printf("%02x ", *p);
                p++;
            }
            printf("\n");
        } else {
            int a;
            is >> a;
            auto *p = (u_int8_t *) &a;
            for (int i = 0; i < 4; ++i) {
                printf("%02x ", *p);
                p++;
            }
            printf("\n");
        }
```

**1207. 负基数进制转换**

```c++
#include<iostream>
#include<vector>
using namespace std;
int main() {
	int a,b;
	cin>>a>>b;
	vector<int>v;
	if(a==0)
	   v.push_back(0);
	while(a) {
		if(a%b>=0) {
			v.push_back(a%b);
			a/=b;
		} else {
			v.push_back(-b+a%b);
			a=1+a/b;
		}
	}
	for(int i = v.size()-1; i >= 0; i--) {
		if(v[i]>9) {
			char c=v[i]-10+'A';
			cout<<c;
		} else
			cout<<v[i];
	}
	return 0;
}

```

**质数判断**

```c++
bool isprime(int n) {
    if (n <= 1) return false;
    int sqr = int(sqrt(n * 1.0));
    for (int i = 2; i <= sqr; i++) {
        if (n % i == 0)
            return false;
    }
    return true;
}
```

**1179. 单词的划分**

```c++
#include <iostream>
#include <vector>

using namespace std;

string s;
int mind = 10000;
vector<string> restore;

bool find(string sd) {
    for (int i = 0; i < restore.size(); i++) {
        if (sd == restore[i]) return true;
    }
    return false;
}

void bfs(int p, int sum) {
    int i;
    if (p == s.size()) {
        if (sum < mind) mind = sum;
    } else {
        for (int i = p; i < s.size(); i++) {
            string str = s.substr(p, i - p + 1);
            if (find(str)) {
                int q = i + 1;
                bfs(q, sum + 1);
            }
        }
    }
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        cin >> s;
        restore.clear();
        int n; 
        cin >> n;
        for (int i = 0; i < n; i++) {
            string ssd;
            cin >> ssd;
            restore.push_back(ssd);
        }
        bfs(0, 0);
        cout << mind << endl;
        mind = 10000;
    }
}
```

**1178. 不重复正整数**

```c++
#include <iostream>

using namespace std;

int sum=0;
void dfs(int n,int m)
{
        if(n==0) sum++;
        else if(n<0) return;
        else{
                for(int i=m;i>=1;i--){
                        dfs(n-i,i-1);
                }
        }
}
int main()
{
        int t;cin>>t;
        for(int i=0;i<t;i++){
                sum=0;
                int n,m;cin>>n>>m;
                printf("case #%d:\n",i);
                dfs(n,m);
                cout<<sum<<endl;
        }
}

```

**1176. 求上升子序列和的最大值**

```c++
#include <iostream>
#include <algorithm>
#include <cstring>


#define maxn 4000

using namespace std;

int ans;
int a[maxn];
int dp[maxn + 2];

void solve() {
    int n;
    cin >> n;
    if (n == 0) return;
    memset(a, 0, sizeof(a));
    memset(dp, 0, sizeof(dp));
    ans = -1;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    dp[0] = a[0];
    for (int i = 1; i < n; i++) {
        dp[i] = a[i];
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i]) {
                dp[i] = max(dp[i], dp[j] + a[i]);
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        ans = max(ans, dp[i]);
    }

    cout << ans << endl;
}

int main() {
    int T;
    cin >> T;
    for (int i = 0; i < T; i++) {
        cout << "case #" << i << ":" << endl;
        solve();
    }
}
```

**1175. 统计特定字串模式的个数**

```c++
#include <iostream>

using namespace std;
using i64 = int64_t;
using u64 = uint64_t;

int main() {
    u64 dp[32][32];
    for (u64 i = 0; i < 32; i++) {
        for (u64 j = 0; j < i; j++) {
            dp[i][j] = 0;
        }
        dp[i][i] = 1;
        for (u64 j = i + 1; j < 32; j++) {
            dp[i][j] = 2 * dp[i][j - 1] + ((1 << (j - i - 1)) - dp[i][j - i - 1]);
        }
    }
    int m, n;
    while (cin >> n >> m && m != -1) {
        cout << dp[m][n] << endl;
    }
}
```

**1174. Fj & haozi**

```c++
#include <iostream>

using namespace std;
int n,p,m,t;
int ans = 0;        //方案数 

void dfs(int ind,int time) {
    if(ind > n || time > m) return;
    if(ind == t && time == m) ans++;        //到达终点

    if(ind==n) dfs(ind-1,time+1);
    else if(ind==1) dfs(ind+1,time+1);
    else {
        dfs(ind-1,time+1);
        dfs(ind+1,time+1);
    }
}

int main() {
    int cas;
    cin>>cas;
    while(cas--) {
        ans = 0;
        cin>>n>>p>>m>>t;
        dfs(p,0);
        cout<<ans<<endl;
    }
    return 0;
} 
```

