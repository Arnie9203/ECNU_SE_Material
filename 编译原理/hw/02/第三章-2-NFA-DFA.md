# 第三章-2-NFA-DFA

## 使用 Thompson 构造法为下列正规式构造 NFA，写出每个 NFA 处理符号串“𝑎𝑏𝑎𝑏𝑏𝑎𝑏”过程中的状态转换序列。

### a) $(𝑎 | 𝑏)^∗$

NFA:

![myFiniteStateMachine](/Users/arnold1989/Desktop/myFiniteStateMachine.png)

状态转换序列: 

0 

1 2 4 6

1 3 5 6

1 2 4 6

1 3 5 6

1 3 5 6

1 2 4 6

1 3 5 6

7

### b) $(𝑎^∗ | 𝑏^∗)^∗$

NFA:

![b](/Users/arnold1989/Desktop/b.png)

状态转换序列: 

0

1 2 4 6 8 10

1 3 5 7 9 10

1 2 4 6 8 10

1 3 5 7 9 10

1 3 5 7 9 10

1 2 4 6 8 10

1 3 5 7 9 10

11

### c) $((𝜀 | 𝑎)𝑏^∗)^∗$

NFA:

![c](/Users/arnold1989/Desktop/c.png)

状态转换序列: 

0

1 3 5 6

7 8 9

1 3 5 6

7 8 7 8 9

1 3 5 6

 7 8 9

10

### d) $(𝑎 | 𝑏)^∗𝑎𝑏𝑏(𝑎 | 𝑏)^∗$

NFA:

![d](/Users/arnold1989/Desktop/d.png)

状态转换序列: 

0

1 2 4 6

1 3 5 6

7 8 9 10

11 12 14 16

11 13 15 16

17

## 利用子集构造法将第一题得到的 NFA 转换为 DFA，同样写出分析符号串“ 𝑎𝑏𝑎𝑏𝑏𝑎𝑏”过程中的状态转换。

### a)

```c
ε-closure({0}) = {0, 1, 2, 3, 7} = A
ε-closure(δ(A, a)) = {1, 2, 3, 4, 6, 7} = B
ε-closure(δ(A, b)) = {1, 2, 3, 5, 6, 7} = C
ε-closure(δ(B, a)) = B
ε-closure(δ(B, b)) = C
ε-closure(δ(C, a)) = B
ε-closure(δ(C, b)) = C
```

DFA:

![a1](./%E7%AC%AC%E4%B8%89%E7%AB%A0-2-NFA-DFA.assets/a1.png)

状态转换序列：

A B C B C C B C

### b)

```c
ε-closure({0}) = {0, 1, 2, 3, 4, 5, 8, 9, 10, 11} = A
ε-closure(δ(A, a)) = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11} = B
ε-closure(δ(A, b)) = {1, 2, 3, 4, 5, 7, 8, 9, 10, 11} = C
ε-closure(δ(B, a)) = B
ε-closure(δ(B, b)) = C
ε-closure(δ(C, a)) = B
ε-closure(δ(C, b)) = C
```

DFA:

![b1](./%E7%AC%AC%E4%B8%89%E7%AB%A0-2-NFA-DFA.assets/b1.png)

状态转换序列：

A B C B C C B C

### c)

```c
ε-closure({0}) = {0, 1, 2, 3, 4, 6, 7, 9, 10} = A
ε-closure(δ(A, a)) = {1, 2, 3, 4, 5, 6, 7, 9, 10} = B
ε-closure(δ(A, b)) = {1, 2, 3, 4, 6, 7, 8, 9, 10} = C
ε-closure(δ(B, a)) = B
ε-closure(δ(B, b)) = C
ε-closure(δ(C, a)) = B
ε-closure(δ(C, b)) = C
```

DFA:

![b1](./%E7%AC%AC%E4%B8%89%E7%AB%A0-2-NFA-DFA.assets/b1-6647709.png)

状态转换序列：

A B C B C C B C

### d)

```
ε-closure({0}) = {0, 1, 2, 3, 7} = A
ε-closure(δ(A, a)) = {1, 2, 3, 4, 6, 7, 8} = B
ε-closure(δ(A, b)) = {1, 2, 3, 5, 6, 7} = C
ε-closure(δ(B, a)) = B
ε-closure(δ(B, b)) = {1, 2, 3, 5, 6, 7, 9} = D
ε-closure(δ(C, a)) = B
ε-closure(δ(C, b)) = C
ε-closure(δ(D, a)) = B
ε-closure(δ(D, b)) = {1, 2, 3, 5, 6, 7, 10, 11, 12, 13, 17} = E
ε-closure(δ(E, a)) = {1, 2, 3, 4, 6, 7, 8, 11, 12, 13, 14, 16, 17} = F
ε-closure(δ(E, b)) = {1, 2, 3, 5, 6, 7, 11, 12, 13, 15, 16, 17} = G
ε-closure(δ(F, a)) = F
ε-closure(δ(F, b)) = {1, 2, 3, 5, 6, 7, 9, 11, 12, 13, 15, 16, 17} = H
ε-closure(δ(G, a)) = F
ε-closure(δ(G, b)) = G
ε-closure(δ(H, a)) = F
ε-closure(δ(H, b)) = {1, 2, 3, 5, 6, 7, 10, 11, 12, 13, 15, 16, 17} = I
ε-closure(δ(I, a)) = F
ε-closure(δ(I, b)) = G
```

DFA:

![d1](./%E7%AC%AC%E4%B8%89%E7%AB%A0-2-NFA-DFA.assets/d1.png)

状态转换序列：

A B D B D E F H