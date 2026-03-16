1）

<img src="./hw3.assets/Screenshot%202023-10-16%20at%2018.10.04.png" alt="Screenshot 2023-10-16 at 18.10.04" style="zoom:50%;" />



|  i   | followpos(i) |
| :--: | :----------: |
|  1   |  {1, 2, 3}   |
|  2   |  {1, 2, 3}   |
|  3   |    $\phi$    |

$ S_0 = firstpos(root) = \{1, 2, 3\}$

$move(S_0, a) = followpos(1) = \{1,2,3\} = S_0$

$move(S_0, b) = followpos(2) = \{1,2,3\} = S_0$

![d2](./hw3.assets/d2-7450861.png)



已经是最小DFA，无需简化。



2)

<img src="./hw3.assets/Screenshot%202023-10-16%20at%2018.10.20.png" alt="Screenshot 2023-10-16 at 18.10.20" style="zoom:50%;" />



|  i   | followpos(i) |
| :--: | :----------: |
|  1   |  {1, 2, 3}   |
|  2   |  {1, 2, 3}   |
|  3   |    $\phi$    |

$ S_0 = firstpos(root) = \{1, 2, 3\}$

$move(S_0, a) = followpos(1) = \{1,2,3\} = S_0$

$move(S_0, b) = followpos(2) = \{1,2,3\} = S_0$

![d2](./hw3.assets/d2-7450872.png)

已经是最小DFA，无需简化。



3)

<img src="./hw3.assets/Screenshot%202023-10-16%20at%2018.10.30.png" alt="Screenshot 2023-10-16 at 18.10.30" style="zoom:50%;" />



|  i   | followpos(i) |
| :--: | :----------: |
|  1   |  {1, 2, 3}   |
|  2   |  {1, 2, 3}   |
|  3   |    $\phi$    |

$ S_0 = firstpos(root) = \{1, 2, 3\}$

$move(S_0, a) = followpos(1) = \{1,2,3\} = S_0$

$move(S_0, b) = followpos(2) = \{1,2,3\} = S_0$

![d2](./hw3.assets/d2-7450866.png)



已经是最小DFA，无需简化。



4)

<img src="./hw3.assets/Screenshot%202023-10-16%20at%2018.10.42.png" alt="Screenshot 2023-10-16 at 18.10.42" style="zoom:50%;" />

|  i   |    Pos    |
| :--: | :-------: |
|  1   | {1, 2, 3} |
|  2   | {1, 2, 3} |
|  3   |    {4}    |
|  4   |    {5}    |
|  5   | {6, 7, 8} |
|  6   | {6, 7, 8} |
|  7   | {6, 7, 8} |
|  8   |  $\phi$   |

$ S_0 = firstpos(root) = \{1, 2, 3\}$

$move(S_0, a) = followpos(1) \ \cup \ followups(3)  = \{1,2,3,4\} = S_1$

$move(S_0, b) = followpos(2)   = \{1,2,3\} = S_0$

$move(S_1, a) = followpos(1) \ \cup \ followups(3)  = \{1,2,3,4\} = S_1$

$move(S_1, b) = followpos(2) \cup \ followups(4)   = \{1,2,3,5\} = S_2$

$move(S_2, a) = followpos(1) \ \cup \ followups(3)  = \{1,2,3,4\} = S_1$

$move(S_2, b) = followpos(2) \cup \ followups(5)   = \{1,2,3,6,7,8\} = S_3$

$move(S_3, a) = followpos(1) \ \cup \ followups(3) \cup \ followups(6)  = \{1,2,3,4,6,7,8\} = S_4$

$move(S_3, b) = followpos(2) \cup \ followups(7)   = \{1,2,3,6,7,8\} = S_3$

$move(S_4, a) = followpos(1) \ \cup \ followups(3) \cup \ followups(6)  = \{1,2,3,4,6,7,8\} = S_4$

$move(S_4, b) = followpos(2) \cup \ followups(4) \cup \ followups(7)   = \{1,2,3,5,6,7,8\} = S_5$

$move(S_5, a) = followpos(1) \ \cup \ followups(3) \cup \ followups(6)  = \{1,2,3,4,6,7,8\} = S_4$

$move(S_5, b) = followpos(2) \cup \ followups(5) \cup \ followups(7)   = \{1,2,3,5,6,7,8\} = S_3$

![d2](./hw3.assets/d2-7450964.png)

|      | S0   | S1   | S2   | S3   | S4   | S5   |
| ---- | ---- | ---- | ---- | ---- | ---- | ---- |
| a    | S1   | S1   | S1   | S4   | S4   | S4   |
| b    | S0   | S2   | S3   | S3   | S5   | S3   |

S3和S5可以合并，接着S4和S3又可以合并。

|      | S0   | S1   | S2   | S3   |
| ---- | ---- | ---- | ---- | ---- |
| a    | S1   | S1   | S1   | S3   |
| b    | S0   | S2   | S3   | S3   |

DFA可以化简为：

![d2](./hw3.assets/d2-7450897.png)
