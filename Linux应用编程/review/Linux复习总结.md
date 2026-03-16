# Linux复习总结

硬链接：一个指向文件数据的直接指针，和所链接的文件共享一个inode。等价，删除其中一个并不会影响另一个的访问。不能跨越文件系统，不能指向目录。

软链接：指向另一个文件路径的特殊文件，有自己的inode。

**Shell：用户与内核交互接口；指令解释器；每个登录用户都有一个shell为其工作**

**使用命令行解释方式执行用户指令**

**bash、TC shell、Korn shell**

man、--help、info

```
echo "Hello"
echo $HOME
echo $SHELL
echo -e "Lin \n Fuck"
```

uname 显示操作系统信息

who 查看当前登录用户信息

**date 显示系统日期**

```
date
date -d @12334353 
```

时间戳开始的秒数

一切都是文件

普通、目录、设备文件

ls

```
-a 显示以.开头的文件
-F 用*标记可执行文件，用/标记目录，用@标记符号链接
-l 以列表形式显示文件属性
-t 按最后修改时间排序（降序）
-u 按最后访问时间排序
-r 逆序排序
-R 递推显示子目录和文件
```

cd

```
cd home/draco/Documents
cd Downloads
cd ..
cd
```

mkdir

```
mkdir test
mkdir test1 test2 test/subtest
mkdir test
mkdir: cannot create directory 'test': File exists
mkdir test
mkdir: cannot create directory 'test': Permmision denied
```

rmdir

删除空目录

-p 删除空目录树



cp

```
-b 为已存在目标文件创建备份
-n 不覆盖已有目标文件
-i 覆盖时询问
-R 递推复制子目录和文件
```

```
cp workspace/helloworld.c Documents
cp -R workspace Documents/new
```



mv

```
-b 为已存在目标文件创建备份
-n 不覆盖已有目标文件
-i 覆盖时询问
```



rm

```
-f 强制删除
-i 删除时询问
-R 递推删除子目录和文件
```



cat

```
cat hello.c
cat hello.c hello.txt > double
cat double
```



tar

```
-c 创建存档
-x 提取存档
-t 显示存档中的文件
-f 指定存档名称
-v 显示执行过程
-z 同时使用gzip压缩文档
```

```
-cvf
-xvf
-czvf
-xzvf
```



gzip

压缩文件，解压缩文件

```
-d 解压缩
-k 保留原文件
-l 显示压缩文件内容
-r 递推压缩子目录和文件
```



用户管理相关命令

sudo

**暂时**以root权限执行命令

使用时会要求**输入当前用户的密码**

```
sudo !!
```



adduser

添加新用户

adduser 用户名

以交互方式简单方便的添加用户

为用户设定密码

为用户创建同名用户组和主目录

```
sudo adduser john
Enter new UNIX password:  [输入密码]
Retype new UNIX password: [再次输入密码]
passwd: password updated successfully
Changing the user information for john
Enter the new value, or press ENTER for the default
    Full Name []: [输入全名，可留空]
    Room Number []: [输入房间号，可留空]
    Work Phone []: [输入工作电话，可留空]
    Home Phone []: [输入家庭电话，可留空]
    Other []: [输入其他信息，可留空]
Is the information correct? [Y/n] [按Y确认]

```



passwd

修改用户密码

```
-d 删除用户密码
-l 锁定用户，阻止登录
-u 解锁用户

passwd john
```



usermod

```
-c 账号说明
-d 修改主目录
-s 修改默认shell
-g 修改主群组
-G 修改附加群组
-L 锁定用户，阻止登录
-U 解锁用户
```

`usermod` 命令用于修改已存在的用户帐户的属性和设置。您提供的选项是正确的，它们允许您更改用户的不同属性。以下是一些示例说明如何使用 `usermod` 命令来执行这些操作：

1. **修改账号说明 (-c)：**
   ```
   sudo usermod -c "新的账号说明" 用户名
   ```
   示例：将用户 "john" 的账号说明修改为 "John Smith"。
   ```
   sudo usermod -c "John Smith" john
   ```

2. **修改主目录 (-d)：**
   ```
   sudo usermod -d /新的主目录路径 用户名
   ```
   示例：将用户 "jane" 的主目录修改为 "/home/jane_new"。
   ```
   sudo usermod -d /home/jane_new jane
   ```

3. **修改默认 shell (-s)：**
   ```
   sudo usermod -s /bin/新的shell 用户名
   ```
   示例：将用户 "bob" 的默认 shell 修改为 "/bin/bash"。
   ```
   sudo usermod -s /bin/bash bob
   ```

4. **修改主群组 (-g)：**
   ```
   sudo usermod -g 新的主群组 用户名
   ```
   示例：将用户 "alice" 的主群组修改为 "users"。
   ```
   sudo usermod -g users alice
   ```

5. **修改附加群组 (-G)：**
   ```
   sudo usermod -G 附加群组1,附加群组2,... 用户名
   ```
   示例：将用户 "charlie" 添加到附加群组 "developers" 和 "designers"。
   ```
   sudo usermod -G developers,designers charlie
   ```

6. **锁定用户 (-L)：**
   ```
   sudo usermod -L 用户名
   ```
   示例：锁定用户 "guest"，阻止其登录。
   ```
   sudo usermod -L guest
   ```

7. **解锁用户 (-U)：**
   ```
   sudo usermod -U 用户名
   ```
   示例：解锁之前锁定的用户 "guest"，允许其登录。
   ```
   sudo usermod -U guest
   ```

这些示例说明了如何使用 `usermod` 命令来修改用户帐户的不同属性和设置。请注意，具体命令的语法和选项可能因Linux发行版的不同而有所差异，上述示例是通用的用法，但某些发行版可能有一些额外的选项或配置。如有疑问，可以查阅相关发行版的文档或手册。



deluser

删除用户

```
--group 删除用户组
--remove-home 删除用户主目录
--remove-all-files 删除系统中owner是该用户的所有文件
```



su

切换用户

```
- 复制当前环境变量
-c 以该用户身份执行一条命令，不切换用户
```

```
-rw-r--r--    1 arnold1989  staff      19968 Nov 14 12:27 Thumbs.db
```

```
- 表示普通文件
d 表示目录
l 表示符号链接

r 可读，w 可写，x 可执行，- 无权限

9位字符串
• 前三位表示所有者权限
• 中三位表示用户组权限
• 后三位表示其他用户权限

• 所有权和用户组所有权
• 文件所有者可以修改文件权限
• 文件所有者对文件的操作权限显示在权限字符串的前三位
• 用户组所有者对文件的操作权限显示在权限字符串的中三位

• 文件的字符数，与实际占用空间不同
• 目录的大小取决于所包含的文件名，显示的是预期值

• 文件最后修改的时间戳
```



chmod

改变文件权限

```
-R 递推改变所有子目录和文件权限
```

`chmod` 命令用于改变文件或目录的权限。它允许您添加或删除文件的读取（r）、写入（w）和执行（x）权限，以及指定绝对权限。以下是 `chmod` 命令的基本格式和常用选项：

**命令格式：**
```
chmod [选项] mode 文件或目录
```

**常用选项：**
- `-R`：递归改变所有子目录和文件的权限。

**mode：**
- mode 由以下组成：
  - 类别（u、g、o、a）：表示权限将应用于哪个用户类别。
  - 操作（+、-、=）：表示对权限的操作，增加、删除或指定绝对权限。
  - 权限（r、w、x）：表示要改变的权限。

**示例用法：**

1. **给文件添加读权限：**
   ```
   chmod +r 文件名
   ```
   示例：给文件 "example.txt" 添加读权限。
   ```
   chmod +r example.txt
   ```

2. **删除文件的写权限：**
   ```
   chmod -w 文件名
   ```
   示例：从文件 "document.doc" 中删除写权限。
   ```
   chmod -w document.doc
   ```

3. **为目录赋予执行权限：**
   ```
   chmod +x 目录名
   ```
   示例：为目录 "myfolder" 添加执行权限，允许进入该目录。
   ```
   chmod +x myfolder
   ```

4. **指定绝对权限：**
   ```
   chmod 755 文件名
   ```
   这里，755 表示了三个不同的权限组：所有者（u）、用户组（g）和其他用户（o）的权限。具体权限如下：
   - 所有者（u）：读取、写入和执行权限（4 + 2 + 1 = 7）。
   - 用户组（g）：读取和执行权限（4 + 1 = 5）。
   - 其他用户（o）：读取和执行权限（4 + 1 = 5）。

   示例：将文件 "script.sh" 的权限设置为 755。
   ```
   chmod 755 script.sh
   ```

5. **递归改变目录及其内容的权限：**
   ```
   chmod -R 权限 目录名
   ```
   示例：递归地将目录 "mydir" 及其所有子目录和文件的权限设置为读取和写入。
   ```
   chmod -R +rw mydir
   ```

这些示例说明了如何使用 `chmod` 命令来改变文件和目录的权限。请注意，权限数字可以根据需要进行调整，以满足特定的安全要求。



八进制权限表示

```
• 读权限：4 （100）
• 写权限：2 （010）
• 执行权限：1 （001）

默认普通文件权限：
• 666 rw-rw-rw-

• r 读权限：是否可以访问文件名列表
• w 写权限：是否可以创建或删除文件
• x 执行权限：是否可以在路径中使用
```



umask

• 命令功能：设定默认权限

• 命令格式：umask [八进制权限掩码]

• 作用：最终权限 = **默认权限码- 权限掩码**

```
umask 022
```



chown (change owner)

改变文件所有者

**需要superuser权限才能执行**

```
sudo chown nancy hellow.c.gz
```



chgrp (change group)

改变文件用户组所有权

需要super user权限

```
sudo chgrp nancy hellow.c.gz
```



文件与inode

每个文件都使用inode编号与一个inode表格相关联

inode表格包含了文件的属性：

• 类型，权限，链接数，所有者，用户组，文件大小，修改时间

• 一个指向文件存储磁盘区块的指针数组

文件在一个文件系统中有唯一的inode编号

**但是一个inode不一定只对应一个文件**

```
使用 ls –i 命令查看文件inode编号
```



文件链接

一个文件可以有多个文件名，**称为一个文件有多个链接**，可以通过任意一个**链接访问该文件**



ln

创建一个链接

```
• 硬链接：创建一个具有相同inode编号的文件名
• 符号链接：创建一个拥有独立inode的文件指向链接的文件

-s 创建符号链接
-f 强制创建链接（当链接名已被使用时）
```

**硬链接的作用**

**可以**在文件**实际位置发生变化时**使用链接访问文件

假设程序中引用了如下位置的文件：file/data.txt

之后该文件被移动到了新目录：newfile/data.txt

为了避免修改程序，可以在file目录中创建一个newfile/data.txt的**硬链接**

```
ln newfile/data.txt file
ls -li file
ls -li newfile
```

**可以防止意外删除：使用rm命令只是删除了一个链接**



**符号链接的作用**

符号链接类似于windows系统中的快捷方式

创建一个指向该文件的指针文件???

**支持跨文件系统建立链接**



**对比和区别！！！**

硬链接：

指向文件数据的直接指针，硬链接和它所链接的文件共享同一个inode

硬链接和原始文件在文件系统中是等价的，删除其中一个不会影响另一个的访问

硬链接不能跨文件系统，也不能链接到目录



符号链接：

是一个指向另一个文件路径的特殊文件

符号链接有自己的inode，和它所链接的文件的inode是不同的

如果删除了符号链接所指向的原始文件，符号链接将变成一个指向不存在的文件的无效链接

符号链接可以跨文件系统，也可以链接到目录



stat

查看文件属性



touch

```
-a 只改变访问时间
-c 不创建文件
-m 只改变修改时间
-t 使用YYMMDDhhmm更新时间
```



wc (word count)

计算行数、字数和字符数

```
-c 计算字符数
-l 计算行数
-w 计算字数
wc see
wc -l hello.c
```



find

查找文件

```
-name 按文件名查找
-perm XXX 按权限查找
-type f, d, l 按类型查找
-user 按所有者查找
-group 按用户组所有者查找
-ctime -x +x 按创建时间查找

find ./Documents/ -name aa.txt
find ./Documents/ -type d
```



Shell:用户可操作系统之间的接口



 **当用户登录到系统时，有一个shell进程随之启动，并在用户注销时终止**

用户输入的命令是shell的输入

```
shell处理命令的步骤：
• 查找命令中的元字符
• 把这些元字符替换成对应的实际操作参数
• 将重新生成的指令传给内核执行
• 等待命令完成，提示符重新出现，等待下一条命令
```



Shell种类

Bourne系列：

- /bin/sh
- /bin/ksh
- /bin/bash

C Shell系列：

- /bin/csh
- /bin/tcsh

echo $SHELL



```
通配符 匹配内容
* 任意数量的任意字符
？ 单个任意字符
[abc] a, b, c中的任一个字符
[a-z] ASCII码值在a与z中间的任一个字符
[!a-z] 不在a-z范围内的任一个字符
!(fname) 除fname之外的所有文件名
!(f1|f2) 除f1和f2之外的所有文件名
```



以下是对每个命令的功能解释：

1. `ls .??*`：
   - `ls` 命令用于列出目录中的文件和子目录。
   - `.??*` 是一个模式，用于匹配文件名以两个字符的点号（.）开头，后跟至少一个字符的文件或目录。这通常用于显示隐藏文件或目录，因为隐藏文件的名称以点号开头。

   例如，如果在当前目录中有隐藏文件 `.config` 和 `.bashrc`，则该命令将列出这两个文件。

2. `rm *.c`：
   - `rm` 命令用于删除文件。
   - `*.c` 是一个通配符模式，它匹配所有以 `.c` 扩展名结尾的文件。

   例如，如果当前目录中有文件 `file1.c`、`file2.c` 和 `document.c`，则该命令将删除这三个文件。

3. `rm * .c`：
   这个命令似乎有一个额外的空格，应该是 `rm *.c` 才是有效的命令，如前面解释的那样，删除所有以 `.c` 扩展名结尾的文件。

4. `ls c*[!0-9]`：
   - `ls` 命令用于列出目录中的文件和子目录。
   - `c*[!0-9]` 是一个模式，它匹配以字母 "c" 开头，后跟至少一个非数字字符的文件或目录。

   例如，如果在当前目录中有文件 `cat.txt`、`car.jpg`、`123.txt` 和 `cup.gif`，则该命令将列出 `cat.txt` 和 `car.jpg`，因为它们匹配模式。

5. `cp file f[1-3]`：
   - `cp` 命令用于复制文件或目录。
   - `file` 是要复制的源文件。
   - `f[1-3]` 是一个模式，它匹配文件名以 "f" 开头，后跟数字 1、2 或 3 的文件。

   例如，如果存在文件 `file`、`f1`、`f2` 和 `f3`，则该命令将复制 `file` 到 `f1`、`f2` 和 `f3`。

6. `cp f[1-3] file`：
   - `cp` 命令用于复制文件或目录。
   - `f[1-3]` 是一个模式，它匹配文件名以 "f" 开头，后跟数字 1、2 或 3 的文件。
   - `file` 是目标文件的名称。

   例如，如果存在文件 `f1`、`f2` 和 `f3`，则该命令将复制 `f1`、`f2` 和 `f3` 到名为 `file` 的目标文件。



```
使用引号
• 双引号：禁止通配符替换
• 单引号：禁止通配符、变量名和命令替换
```



**命令替换**

 反引号\`命令`：使用命令的结果来替换命令

```
echo -e "The user list is \n `who`"
echo The current time is `date`
```

$(命令）：整个替换成括号中命令的结果

```
 echo The current time is $(date)
```



**命令的输入输出流**

输入和输出终端：键盘、显示器

命令的输入和输出字符流：

• 标准输入流：连接到**键盘**的输入

• 标准输出流：连接到**显示器**的输出

• 标准错误流：连接到**显示器的错误消息输出**

三种标准输入和输出源：

**• 终端**

**• 文件**

**• 管道**



输入输出重定向到文件

```
cat -foo
echo content > file
echo content >> file 追加
wc < file
cat foo 2> errofile

互相重定向
1>&2
2>&1

0 标准输入
1 标准输出
2 标准错误
```



对于过滤器来说，输入输出流的顺序是不重要的



```
 ( ls –l *.txt; wc *.txt ) > all
```



**管道**

一个命令的输出作为另一个命令的输入

```
who -a | cat > userlist
(cat f1; echo var2) | wc -l
ls | cat - file | wc
```

优点：

**• 处理速度快**

**• 不产生中间文件结果**



**Shell 变量**

环境变量：shell已经定义的变量，如HOME，SHELL，PATH

变量赋值：variable=value

变量引用：$var_name （可使用转义符 \ 和单引号来避免替换）



环境变量

• 设置环境变量：export 变量名=变量值
• 引用环境变量：$变量名
• 查看环境变量：env命令

```
常用环境变量：
• HOME 用户目录
• PATH 命令执行路径，用冒号分隔，Shell会按PATH中给出的顺序搜索目录
• PWD 当前工作目录的绝对路径名
• UID 当前用户的识别号
• RANDOM 一个随机数
```

**数组**

```
declare -a 数组变量名
array[0]=value0
array=(0 1 2 3)
array=(0 [3]=1 2) /最终创建的数组 array 包含四个元素，分别是：0、未赋值的元素、1 和 2
使用循环语句赋值
${array[i]} 访问数组array的第i个元素
${array[*]}或${array[@]} 访问数组array的所有元素
${#array[*]}或${#array[@]} 数组array的元素个数
unset array 销毁数组array
unset array[i] 销毁数组array中的第i个元素
```

可以通过特定的形式在脚本中引用这些参数

• 超过9个参数时，可使用shift命令将参数移位

```
位置参数 说明

$0 所执行命令的名字

$1--$9 命令行参数1到9的名字

$* 所有命令行参数组合成的字符串

$# 命令行参数的个数

$$ 当前shell的进程ID号

$? 最近一次命令的退出状态（正常0）

$! 最近一次后台进程的ID号
```

超过9个参数时，可使用shift命令将参数移位



• 正常退出 exit 0

• 出错退出 exit 1

可以使用参数$?查看上一条命令的退出状态



顺序执行：在同一行内使用;分隔命令

条件执行：使用逻辑运算符&&和||分隔命令

• cmd1 && cmd2 若cmd1成功，则执行cmd2

• cmd1 || cmd2 若cmd1失败，则执行cmd2



**shell语法很少 几乎没有 不看也是可以的**



**一共讲过几种编程的语言/方式？识别一下**？？？

SHELL、perl、awk、c、cmake、...？



tr (translate)

```
-d 删除字符
-s 压缩连续字符
```

tr命令只接受标准输入中的数据，不接受文件作为参数



cmp

 注意：比较的文件必须是有序的



**以从大到小的顺序列出当前目录中的文件**

```
ls -l | sort -k 5 -nr | tr -s " " | cut -d" " -f5,9
```

**统计一个文件中每个单词出现的次数**

```
tr "\t"" "\n\n\n" <psdex | sort | uniq -c | pr -t -3
```

**比较两个目录中文件的差别并显示**

```
diff -r directory1 directory2
```



- `abc*` 匹配 "ab" 后跟着零个或多个字符 "c" 的字符串，例如 "ab", "abc", "abcc", 等。
- `^[a-z]\{1,\}[0-9]*` 匹配以一个或多个小写字母开头，后跟零个或多个数字的行。
- `^[^a-zA-Z]` 匹配以非字母字符开头的行。
- `^.*[a-z]*\_[0-9].*$` 匹配包含一个或多个小写字母后跟下划线和一个数字的行。

 [0-9]*\.?[0-9]+ 这个正则表达式匹配一个数字，可能有小数点（可以没有），然后后面跟着一个或多个数字。这可以匹配整数或浮点数，例如 "42"、"3.14"、"0.12345" 等。

 (a|b|cd)[0-9] 这个正则表达式匹配一个字母 "a"、"b" 或 "cd"，后面紧跟一个数字。例如，它可以匹配 "a1"、"b7"、"cd9" 等。

 (a|b|c)d[0-9] 这个正则表达式匹配一个字母 "a"、"b" 或 "c"，后面紧跟字母 "d"，然后后面跟着一个数字。例如，它可以匹配 "ad3"、"bd0"、"cd9" 等。



grep

以下是对每个使用正则表达式的 `grep` 命令的解释：

1. `grep –i “^draco” /etc/passwd`：
   - `-i` 选项表示忽略大小写。
   - `"^draco"` 是正则表达式，它匹配以 "draco" 开头的行。
   - `/etc/passwd` 是要在其中搜索的文件路径。

   这个命令用于在 `/etc/passwd` 文件中搜索以 "draco" 开头的行，并忽略大小写。它将匹配类似于 "draco"、"Draco"、"draco123" 等行。

2. `grep –E “[0-9]+$” files`：
   - `-E` 选项表示使用扩展正则表达式。
   - `“[0-9]+$”` 是正则表达式，它匹配以一个或多个数字结尾的行。
   - `files` 是要在其中搜索的文件。

   这个命令用于在文件中搜索以数字结尾的行。例如，它可以匹配类似于 "123"、"4567" 等行。

3. `grep –l “#include<class1.h>” *.c`：
   - `-l` 选项表示只显示包含匹配的文件名。
   - `“#include<class1.h>”` 是要搜索的文本字符串。
   - `*.c` 是要在其中搜索的所有以 ".c" 结尾的文件。

   这个命令用于搜索所有以 ".c" 结尾的文件，找到包含文本字符串 "#include<class1.h>" 的文件，并列出它们的文件名。

4. `grep –e “-mtime” files`：
   - `-e` 选项表示指定要搜索的模式或字符串。
   - `"–mtime"` 是要搜索的文本字符串。
   - `files` 是要在其中搜索的文件。

   这个命令用于在文件中搜索包含文本字符串 "-mtime" 的行。

5. `grep –v “^draco” files`：
   - `-v` 选项表示反向匹配，即匹配不包含模式的行。
   - `"^draco"` 是正则表达式，它匹配以 "draco" 开头的行。
   - `files` 是要在其中搜索的文件。

   这个命令用于在文件中搜索不以 "draco" 开头的行，从而排除包含该模式的行。

6. `find ./ –name “.c” –exec grep –l “#include<class1.h>” {} \;`：
   - `find` 命令用于在文件系统中查找文件和目录。
   - `./` 表示从当前目录开始搜索。
   - `–name “.c”` 指定要查找的文件名模式，这里是所有以 ".c" 结尾的文件。
   - `-exec` 选项允许在找到的文件上执行命令。
   - `grep –l “#include<class1.h>” {}` 是要在找到的每个文件上运行的命令，它会搜索包含文本字符串 "#include<class1.h>" 的行。
   - `\;` 表示 `-exec` 命令的结束。

   这个命令用于在当前目录及其子目录中查找所有以 ".c" 结尾的文件，并检查它们是否包含文本字符串 "#include<class1.h>"，并列出包含该字符串的文件名。

7. `grep –iE “^(draco|qin).*/bash$” /etc/passwd`：
   - `-i` 选项表示忽略大小写。
   - `-E` 选项表示使用扩展正则表达式。
   - `“^(draco|qin).*/bash$”` 是正则表达式，它匹配以 "draco" 或 "qin" 开头，后跟任意字符（`.*`），并以 "/bash" 结尾的行。
   - `/etc/passwd` 是要在其中搜索的文件路径。

   这个命令用于在 `/etc/passwd` 文件中搜索行，这些行以 "draco" 或 "qin" 开头，后跟任意字符，然后以 "/bash" 结尾，并且忽略大小写。



**sed 流编辑器**（要考）

对数据流进行定位操作

sed [option] ‘address action’ Files

address 定位指定行

action 执行指定的编辑操作

```
-e 使用多条指令
-f 从文件中获取指令
-n 使用p指令时禁止默认输出方式
```

下面是您提到的一些 `sed` 命令的功能和用法，以及它们的 Markdown 表格形式：

| 命令            | 功能                                | 用法示例                      |
| --------------- | ----------------------------------- | ----------------------------- |
| `i`             | 插入文本到指定行之前                | `sed '3i This is a new line'` |
| `a`             | 追加文本到指定行之后                | `sed '5a This is an append'`  |
| `c`             | 修改指定行的文本                    | `sed '2c This is a change'`   |
| `d`             | 删除指定行                          | `sed '4d'`                    |
| `p`             | 打印匹配的行                        | `sed -n '/pattern/p'`         |
| `q`             | 读取到指定行后退出                  | `sed '6q'`                    |
| `r fname`       | 将文件 `fname` 的内容放在指定行后   | `sed '3r file.txt'`           |
| `w fname`       | 将指定行写入文件 `fname`            | `sed -n '2w output.txt'`      |
| `=`             | 打印指定行号                        | `sed -n '='`                  |
| `s/str1/str2/`  | 用 `str2` 替换指定行中第一个 `str1` | `sed 's/old/new/'`            |
| `s/str1/str2/g` | 用 `str2` 替换指定行中所有 `str1`   | `sed 's/old/new/g'`           |

请注意，这些命令是在 `sed`（流编辑器）中使用的，用于处理文本数据的各种操作，例如插入、删除、替换等。这些命令可以通过命令行使用，也可以包含在 `sed` 脚本文件中。在示例中，`pattern` 表示要匹配的文本模式，`file.txt` 和 `output.txt` 是文件名。

这些命令和用法可以根据特定的需求和文本处理任务来进行调整和扩展。



以下是您提到的一些 `sed` 命令和功能的说明，以 Markdown 表格形式列举：

| 命令/功能                                              | 描述                                                         |
| ------------------------------------------------------ | ------------------------------------------------------------ |
| `sed '5q' file`                                        | 截取文件前五行。                                             |
| `sed '/pattern/s/str1/str2/' file`                     | 替换包含指定模式的行中的第一个 `str1` 为 `str2`。            |
| `sed -n '/pattern/p' file`                             | 打印包含指定模式的行。                                       |
| `sed -n '$=' file`                                     | 打印文件的行数。                                             |
| `sed -n '4,$!p' file`                                  | 打印文件的前 3 行。                                          |
| `sed -n '/<head>/,/<\/head>/w output.html' input.html` | 将位于 `<head>` 和 `</head>` 之间的行写入 `output.html` 文件。 |
| `sed '1i\ ...' file`                                   | 在第一行之前插入文本。                                       |
| `sed '1a\ ...' file`                                   | 在第一行之后插入文本。                                       |
| `sed '1c\ ...' file`                                   | 修改第一行的文本。                                           |
| `sed '/^#/d' file`                                     | 删除以 `#` 开头的注释行。                                    |
| `sed '/^[ ]*$/d' file`                                 | 删除空白行（只包含空格或制表符的行）。                       |
| `sed 's/pattern//g' file`                              | 删除行中的指定模式 `pattern`。                               |
| `sed 's/Professor/Associate &/g' files`                | 在替换模式中使用 `&` 来匹配源模式，并在替换中添加 "Associate"。 |
| `ls –l \| sed –n '/^.\{2,8\}w/p'`                      | 查找具有写权限的文件。                                       |
| `sed –n '/021[0-9]\{8\}p' contact`                     | 查找通讯录文件 `contact` 中以 "021" 开头的 11 位电话号码。   |
| `sed 's/\([a-zA-Z]*\) *\([a-zA-Z]*\)/\2, \1/' contact` | 将通讯录文件 `contact` 中的姓名顺序颠倒。                    |

这些 `sed` 命令和功能用于处理文本数据的各种操作，包括搜索、替换、插入、删除等，可以根据特定的需求和文本处理任务进行调整和扩展。



**C最大的区别是什么？？？和其它语言**

*是一门编译语言，而不是脚本语言*

C、Shell、Awk、Perl 等编程语言之间存在许多区别，以下是其中一些最显著的区别：

1. **类型和用途**：
   - C 是一种编译型语言，通常用于系统编程和底层开发，具有强大的性能和控制能力。
   - Shell 是一种脚本语言，用于自动化任务和命令行脚本编写，特别适用于系统管理和文件操作。
   - Awk 是一种用于文本处理的编程语言，通常用于从文本数据中提取和处理信息。
   - Perl 是一种通用脚本语言，用于开发各种应用，包括文本处理、网络编程、Web开发等。

2. **编程范式**：
   - C 是一种过程式编程语言，程序按顺序执行一系列命令和函数。
   - Shell 支持脚本式编程，可以编写脚本来执行一系列命令，也支持一些过程式编程特性。
   - Awk 是一种解释性编程语言，专注于文本处理，支持模式匹配和数据流处理。
   - Perl 是一种多范式编程语言，支持面向对象编程、函数式编程和过程式编程，非常灵活。

3. **语法和表达力**：
   - C 的语法较为复杂，需要显式内存管理，但具有高性能。
   - Shell 的语法较为简单，适用于快速编写命令行脚本，但性能较低。
   - Awk 的语法专注于文本处理，支持强大的文本模式匹配和数据操作。
   - Perl 的语法非常灵活，具有丰富的内置函数和模块，适用于各种任务。

4. **生态系统和库**：
   - C 有广泛的标准库和第三方库，可用于系统编程、图形界面开发等各种领域。
   - Shell 脚本可以利用系统命令和工具，但通常不需要额外的库。
   - Awk 有内置的文本处理功能，也支持扩展功能。
   - Perl 有庞大的CPAN（Comprehensive Perl Archive Network）生态系统，包括数千个模块，用于各种任务。

5. **性能**：
   - C 通常具有最高的性能，因为它是一种编译型语言，直接编译成本地机器代码。
   - Shell 和 Awk 是解释性语言，性能较低，适用于简单的脚本和文本处理。
   - Perl 的性能介于编译型语言和解释型语言之间，适用于许多任务。

6. **学习曲线**：
   - C 的学习曲线相对陡峭，需要理解指针、内存管理等概念。
   - Shell 和 Awk 学习曲线较为平稳，适用于入门级开发者。
   - Perl 的学习曲线因其灵活性而有一定挑战，但也适合初学者。

选择编程语言取决于任务的性质、性能需求、开发人员的经验和项目的要求。每种语言都有其优势和适用场景。



使用C语言编译器gcc编译源文件，**生成独立可执行文件**

 gcc编译格式：

```
• gcc 源文件名 #生成的目标文件名为默认文件名a.out

• gcc 源文件名–o 目标文件名

• gcc–o 目标文件名 源文件名
```

C编译器不做数组边界检查，可以访问为声明的数组下标项，但很危险

数组的实质是指向一组连续内存空间的指针

数组名表示的是数组中第一个元素的内存位置

 C语言中不能直接比较两个字符串 (st1 == st2是非法的)



预处理、编译、汇编和链接

以下是常见的 `gcc` 选项和文件类型，以及它们的含义和示例：

| 文件类型 | 对应程序             | 含义                                         | 示例                                          |
| -------- | -------------------- | -------------------------------------------- | --------------------------------------------- |
| `.c`     | C语言源程序          | C 语言源代码文件                             | `gcc -o output.o input.c`                     |
| `.s`     | 汇编语言源程序       | 汇编语言源代码文件                           | `gcc -o output.s input.s`                     |
| `.i`     | 经过预处理的源程序   | 经过 C 预处理器处理的源代码文件              | `gcc -o output.i -E input.c`                  |
| `.h`     | 预处理文件（头文件） | C 头文件，通常包含在 C 源文件中              | 不需要直接编译，但在 C 源文件中包含 `.h` 文件 |
| `.a`     | 编译后的库文件       | 静态库文件，包含多个目标文件                 | `gcc -o output -static input.c -L. -lmylib`   |
| `.o`     | 目标文件             | 编译后的目标文件，可以用于链接生成可执行文件 | `gcc -o output input.o`                       |

| 选项      | 含义                                         | 示例                                       |
| --------- | -------------------------------------------- | ------------------------------------------ |
| `-o file` | 将目标文件保存到指定文件 `file`              | `gcc -o output input.c`                    |
| `-E`      | 只做预处理，生成经过预处理的 `.i` 文件       | `gcc -E -o output.i input.c`               |
| `-S`      | 只做预处理和编译阶段，生成汇编代码 `.s` 文件 | `gcc -S -o output.s input.c`               |
| `-c`      | 不做连接步骤，生成目标文件 `.o`              | `gcc -c -o output.o input.c`               |
| `-I dir`  | 在头文件搜索路径中加入指定目录 `dir`         | `gcc -I/usr/include -o output input.c`     |
| `-L dir`  | 在库文件搜索路径中加入指定目录 `dir`         | `gcc -L/usr/lib -o output input.c -lmylib` |
| `-l lib`  | 连接指定库文件 `lib`                         | `gcc -o output input.c -lmylib`            |
| `-O[0-3]` | 根据指定级别进行编译优化                     | `gcc -O2 -o output input.c`                |

上述表格总结了 `gcc` 常见的文件类型、选项以及它们的含义，并提供了示例命令，以便您了解如何使用这些选项和处理不同类型的文件。不同的选项和文件类型可用于控制编译过程和生成目标文件、库文件或可执行文件。

```
• 预处理
• 预处理器将所有预处理指令替换为编译器可以理解的形式
• 编译
• 编译器将C源代码转换为汇编语言代码
• 汇编
• 汇编器(as)将汇编代码转换成目标代码，但这些代码并不完整
• 链接
• 链接器(ld)将目标代码和系统函数库文件和其他目标文件链接起来，生成单一可执
行文件
```

iso

ESc



系统函数库文件，包括静态链接库.a和动态链接库.so

```
 gcc source –o target –l libfile
```

库文件必须以lib开头，执行-l引用时可以省略lib和.a .so

```
gcc–c file1.c file2.c …编译多个.c文件生成相应的.o目标文件
gcc–o file file1.o file2.o … 链接.o文件生成可执行目标文件file
```



保留目标文件.o的意义

• 假设c文件的编译依赖于a,b文件，当a文件有更新时，只需重新编译a文

件，而不需要重新编译未修改的b文件，只需要在最后阶段链接已有的

b.o文件即可

• 可以合并一组.o文件，构成一个库，供将来使用

• 如何发现某个文件已被更新？

• 可以比较.o文件和其源文件.c的修改时间

• 如果.c文件新于.o文件，则需要重新编译该文件，并重新编译所有依赖于该文件的

文件



在 `gcc` 编译器中，`-L` 和 `-l` 选项用于指定库文件的链接方式，具体解释如下：

- `-L` 选项用于指定库文件搜索路径。它后面通常跟随一个目录路径，告诉编译器在哪里搜索库文件。这是因为库文件可能存储在不同的目录中。例如，`-L/usr/local/lib` 表示告诉编译器在 `/usr/local/lib` 目录中搜索库文件。

- `-l` 选项用于指定要链接的库文件的名称（不包括库文件的前缀和后缀）。通常，库文件的名称是在系统库路径或 `-L` 指定的路径中搜索的。例如，如果要链接名为 `mylib` 的库文件，可以使用 `-lmylib` 选项。编译器会自动在搜索路径中查找库文件，例如 `/usr/local/lib/libmylib.a` 或 `/usr/local/lib/libmylib.so`（具体取决于库文件类型）。

综合使用 `-L` 和 `-l` 可以有效地链接库文件，使得编译器能够找到并使用所需的库。 `-L` 用于指定库文件的搜索路径，而 `-l` 用于指定库文件的名称。

举例来说，如果您有一个名为 `libmylib.a` 的静态库文件存储在 `/usr/local/lib` 目录下，并且您希望链接这个库文件，您可以这样使用 `gcc`：

```shell
gcc -o myprogram myprogram.c -L/usr/local/lib -lmylib
```

这将告诉 `gcc` 在 `/usr/local/lib` 目录中搜索名为 `libmylib.a` 的库文件，并将其链接到您的可执行文件 `myprogram` 中。



**makefile**

**指定**每个文件的**依赖关系**，并在依赖文件**有更新时执行相应的操作**

当一个源文件被修改时，所有**依赖于该**源文件的文件都需要进行重新编译

使用**make**命令来**检查依赖文件的更新状态**并**执行makefile中设定的操作**

makefile文件格式：

```
 包含一组规则，每个规则有如下形式：
• target: dependency_list
		command_list 注意：前面是制表符
• 当dependency_list中的任何文件修改时间晚于target，则执行command_list
```

 当目标文件与依赖项的基名称相同，则不需要command_list

• 例如：quit.o: quit.h quit.c 不需要指定 gcc–c quit.c

可以在依赖项中省略同名源文件本身

• 例如：quit.o: quit.h quit.c 中可以省略quit.c

make命令支持用-f选项指定makefile文件

make命令支持使用target作为参数执行指定规则



以下是一些常见的预定义变量和自动变量，以及它们的含义和示例：

| 变量名称 | 含义                               | 示例                                            |
| -------- | ---------------------------------- | ----------------------------------------------- |
| `CC`     | C 编译器名称，默认为 `cc`          | `CC = gcc`                                      |
| `AS`     | 汇编器名称，默认为 `as`            | `AS = nasm`                                     |
| `RM`     | 文件删除命令名称，默认为 `rm -f`   | `RM = rm -f`                                    |
| `AR`     | 库文件管理命令名称，默认为 `ar`    | `AR = ar`                                       |
| `$*`     | 不包含扩展名的目标文件名称         | `target: source.c`<br>`    echo $*`             |
| `$+`     | 所有依赖文件，以空格分开，可能重复 | `target: dep1.c dep2.c`<br>`    echo $+`        |
| `$<`     | 第一个依赖文件名称                 | `target: dep1.c dep2.c`<br>`    echo $<`        |
| `$?`     | 所有时间戳比目标文件晚的依赖文件   | `target: dep1.c dep2.c`<br>`    echo $?`        |
| `$@`     | 目标文件的完整名称                 | `target: source.c`<br>`    echo $@`             |
| `$^`     | 所有不重复的依赖文件               | `target: dep1.c dep2.c dep1.c`<br>`    echo $^` |

上述表格总结了这些变量的含义和示例用法。这些变量在 Makefile 文件中常用于构建规则中，用于自动化编译和构建过程。不同的变量用于访问不同类型的信息，例如编译器名称、文件操作命令、目标文件名等，以便更有效地管理和构建项目。



ar:生成静态库命令

将.o文件打包成一个静态库，便于管理



生成共享库：

• gcc–shared libname.so file1.o file2.o …

使用共享库：

• 编译时声明：gcc–o main main.c–lname–Ldir



**静态库与共享库**

静态库 动态库

.a .so

在链接时插入目标文件 在运行时调用

运行时不需要库文件 运行时需要指定库文件路径

可执行文件占用空间大 可执行文件占用空间小



• 使用**-l参数链接库文件**

• 对于符合命名规则的库文件，可以直接使用-lname

• **默认库文件路径：/lib和/usr/lib**

• gcc使用**-L选项指定库文件目录**

• 示例： gcc interest.c–lit –L. –lm

•-l参数会优先选择共享库，然后是静态库





在Makefile中管理库文件通常包括创建、更新和链接库文件。您提到了使用 `ar_name(file_name)` 的方式来访问库文件，以及在执行`make`命令时调用`ar`命令对库中的文件进行更新。以下是一个示例说明：

假设您有一个名为`mylib`的库文件，其中包含了两个目标文件`file1.o`和`file2.o`。您可以创建一个Makefile来管理这个库文件。

```make
# Makefile

# 定义库文件名和目标文件
LIBRARY = libmylib.a
OBJS = file1.o file2.o

# 默认目标：构建库文件
all: $(LIBRARY)

# 构建库文件的规则
$(LIBRARY): $(OBJS)
    ar rcs $@ $(OBJS)

# 用于访问库文件的伪目标
.PHONY: ar_name
ar_name:
    @echo "库文件的名称是 $(LIBRARY)"

# 用于更新库文件的伪目标
.PHONY: update_library
update_library: $(LIBRARY)
    @echo "库文件已更新"

# 清理生成的文件
.PHONY: clean
clean:
    rm -f $(LIBRARY) $(OBJS)
```

在这个Makefile中：

- `LIBRARY` 定义了库文件的名称为 `libmylib.a`。
- `OBJS` 定义了目标文件的名称为 `file1.o` 和 `file2.o`。
- 默认目标 `all` 表示构建库文件，它依赖于目标文件列表 `$(OBJS)`，并使用 `ar` 命令将它们打包到库文件中。
- `ar_name` 伪目标用于显示库文件的名称。您可以执行 `make ar_name` 来查看库文件的名称。
- `update_library` 伪目标用于更新库文件。执行 `make update_library` 会调用 `ar` 命令对库文件中的目标文件进行更新。
- `clean` 伪目标用于清理生成的文件。

通过这个Makefile，您可以轻松地管理库文件，包括创建、更新和查看库文件的名称。



内存 有点忘了有没有？（

以下是一些常见的内存分配函数和内存操作函数，以及它们的功能和示例总结，以表格形式列出：

| 函数     | 头文件                | 功能和描述                                     | 示例                                                         |
| -------- | --------------------- | ---------------------------------------------- | ------------------------------------------------------------ |
| `malloc` | `#include <stdlib.h>` | 分配一个动态内存空间，返回指向该内存地址的指针 | `int *ptr = (int *)malloc(10 * sizeof(int));`                |
| `calloc` | `#include <stdlib.h>` | 分配多个动态内存空间，初始化为0，返回指针      | `int *ptr = (int *)calloc(5, sizeof(int));`                  |
| `free`   | `#include <stdlib.h>` | 释放动态内存空间，只能释放已分配的内存         | `free(ptr);`                                                 |
| `memset` | `#include <string.h>` | 初始化指定内存空间的内容                       | `char buffer[10];`<br>`memset(buffer, 0, 10);`               |
| `memcpy` | `#include <string.h>` | 复制内存空间的内容                             | `char source[10];`<br>`char dest[10];`<br>`memcpy(dest, source, 10);` |
| `memcmp` | `#include <string.h>` | 比较两个内存空间的内容                         | `char buffer1[10];`<br>`char buffer2[10];`<br>`int result = memcmp(buffer1, buffer2, 10);` |

这些函数用于在C语言中进行内存分配和内存操作。`malloc` 和 `calloc` 用于分配内存空间，`free` 用于释放已分配的内存。`memset` 用于初始化内存内容，`memcpy` 用于复制内存内容，而 `memcmp` 用于比较内存内容。示例代码展示了如何使用这些函数来完成各种内存操作任务。





以下是系统调用与库函数之间的区别总结成表格形式：

| 特点               | 系统调用                                 | 库函数                               |
| ------------------ | ---------------------------------------- | ------------------------------------ |
| 类型               | 系统资源低层接口                         | 高层应用接口，对低层封装             |
| 操作精细程度       | 高，提供底层资源访问                     | 低，提供更高层次的抽象和封装         |
| 效率               | 有时较低，因为需要进行模式切换和内核交互 | 通常效率较高，因为它们是用户空间函数 |
| 执行模式切换和开销 | 需要切换到内核模式，开销较大             | 开销较低，不需要模式切换             |

系统调用提供了对底层系统资源的直接访问，但由于需要切换到内核模式并进行系统调用，因此可能会有一定的性能开销。库函数则提供了更高层次的抽象，通常在用户空间运行，因此具有较高的效率，但提供的功能可能不如系统调用精细。

选择使用系统调用还是库函数取决于具体的需求和性能要求。通常情况下，开发者会首选库函数，因为它们更易于使用和理解，但在需要直接访问底层资源或需要更高的性能时，系统调用可能是更合适的选择。



进程通信：信号、管道、消息队列、共享内存

进程之间有多种通信方式，主要包括以下几种：

1. **管道（Pipe）**：
   - 管道是一种半双工通信方式，用于在父子进程或兄弟进程之间传递数据。
   - 分为匿名管道（使用`pipe`系统调用）和有名管道（FIFO）两种。

2. **消息队列（Message Queue）**：
   - 消息队列是一种进程间通信的方式，允许不相关的进程通过消息传递来通信。
   - 可以实现进程之间的异步通信。

3. **信号（Signal）**：
   - 信号是一种异步通信方式，用于通知进程发生了某种事件。
   - 进程可以捕获信号并执行相应的处理函数。

4. **共享内存（Shared Memory）**：
   - 共享内存允许多个进程共享同一块内存区域。
   - 进程可以通过读写共享内存来交换数据。

5. **信号量（Semaphore）**：
   - 信号量是一种用于进程同步和互斥的通信方式。
   - 进程可以使用信号量来控制对共享资源的访问。

6. **套接字（Socket）**：
   - 套接字是一种网络编程通信方式，不仅用于不同主机之间的通信，还可用于同一主机上的进程通信（本地套接字）。

7. **文件锁（File Locking）**：
   - 文件锁允许多个进程协调对文件的访问，以避免竞态条件。

8. **共享文件（Shared File）**：
   - 进程可以通过共享文件在文件系统中传递数据。

9. **远程过程调用（RPC）**：
   - RPC允许一个进程调用另一个远程进程中的函数，就像调用本地函数一样。

不同的通信方式适用于不同的情况和需求。选择适当的通信方式取决于进程之间需要传递的数据、通信频率、同步要求等因素。



进程状态

进程在任意时刻都处于一个特定状态

• 可运行状态R：进程创建之后，实际运行之前

• 运行状态R：进程实际运行时

• 睡眠状态S：在等待输入信号时

• 深度睡眠状态D: 进程不响应异步信号

• 挂起状态T：用户按下Ctrl+z挂起进程时

• 僵尸状态Z：父进程不再等待该进程的退出状态时



• linux系统启动时，系统中只有一个可见进程，**叫init，其PID为1**

• 在linux创建进程的唯一方法是复制现有进程，所以init进程是所有随后进程的祖先进程

• **init进程绝不会终止**



守护进程

• 没有和终端相关联的进程

• 不能读和写终端

• 守护进程处于睡眠状态

• 在接受输入信号时被唤醒

• 在TTY列中用?表示



• 打印机守护进程lpsched

• 邮件收发进程sendmail



在命令行末尾加上&：command &



**Shell本身是一个进程。当您在Shell中执行命令（例如`ls`），Shell会创建一个新的子进程来运行该命令。这个子进程执行命令，完成后将结果返回给Shell，然后Shell继续等待您的下一个命令。**

**所以，Shell和命令（例如`ls`）都是进程，Shell负责启动和管理这些子进程，以便与用户进行交互并执行命令。这种父子进程关系使得Shell能够同时执行多个命令并与用户进行交互。**





**一个进程只能由另一个进程来创建**

以下是一些用于查看和设置进程属性的系统调用和库函数，以及它们的用法和示例总结，以表格形式列出：

| 函数                                                         | 描述                          | 示例                                       |
| ------------------------------------------------------------ | ----------------------------- | ------------------------------------------ |
| `int getpid();`                                              | 获取当前进程的进程ID（PID）。 | `int pid = getpid();`                      |
| `int getppid();`                                             | 获取当前进程的父进程的PID。   | `int ppid = getppid();`                    |
| `int getuid();`                                              | 获取当前进程的用户ID（UID）。 | `int uid = getuid();`                      |
| `int getgid();`                                              | 获取当前进程的组ID（GID）。   | `int gid = getgid();`                      |
| `char *getenv(const char *name);`                            | 获取指定环境变量的值。        | `char *path = getenv("PATH");`             |
| `int setenv(const char *name, const char *val, int overwrite);` | 设置或修改环境变量的值。      | `int result = setenv("MY_VAR", "123", 1);` |

这些函数和系统调用允许您查看当前进程的各种属性，例如进程ID、父进程ID、用户ID、组ID以及环境变量的值。示例代码展示了如何使用这些函数和系统调用来获取和设置进程属性。



• Fork：创建已有进程的副本来创建新进程，新进程是原进程的子进程

• Exec：运行一个程序，**用新程序的代码和数据来覆盖自己的映像**

• Wait：父进程等待子进程执行程序，并在子进程退出后记录其退出状态



在shell中执行cat file命令

• shell进程fork自己的副本，生成新的shell进程

• 新的shell进程用cat的可执行映像覆盖自己，运行cat命令

• 原shell进程等待cat终止，然后获取子进程的退出状态



fork创建进程时，子进程会继承父进程的大部分属性

• 创建进程的用户UID和组GID

• 运行该进程的当前目录

• 父进程中打开的所有文件描述符

• 环境变量值



 继承的这些属性是由子进程维护的**副本**，不影响父进程



 **用户定义的变量不会由子进程继承**

• 可使用export命令将变量导出至所有该进程创建的子进程中

• 子进程对变量的修改在父进程中不可见



• 子进程终止，但父进程还没有接收其退出状态时，该子进程处于僵尸状态

当一个子进程终止但其父进程尚未接收其退出状态时，子进程会处于僵尸状态。这发生在子进程已经完成执行，但父进程尚未使用 `wait()` 或类似的系统调用来获取子进程的退出状态。

以下是一个简单的示例，演示了僵尸进程的情况：

```c
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (child_pid == 0) {
        // 子进程
        printf("子进程正在运行\n");
        sleep(2); // 子进程休眠2秒
        printf("子进程完成\n");
        exit(0);
    } else {
        // 父进程
        printf("父进程等待子进程终止\n");
        wait(NULL); // 父进程等待子进程终止
        printf("父进程结束\n");
    }

    return 0;
}
```

在这个示例中，父进程创建了一个子进程，然后等待子进程终止。子进程休眠2秒后退出，但在退出之前，父进程尚未调用 `wait()` 来获取子进程的退出状态。因此，在子进程退出后，它会成为一个僵尸进程。只有当父进程调用 `wait()` 或相关的系统调用来处理子进程的退出状态时，子进程才会完全终止并被清理。



僵尸形成的机制：

• 每一个进程退出时，**内核释放其占用的资源，但是仍然保留其进程号和退出状态**

• 父进程**回收子进程的退出状态，在此之前子进程处于僵尸状态**

• 若父进程退出，**init进程会接管其所有子进程，回收他们的退出状态**

• 若父进程未退出但没有回收子进程状态，则僵尸进程一直存在



wait

等待子进程死亡，并收集子进程退出状态



信号来源：

• 键盘输入：影响前台作业，[Ctrl+c]生成SIGINT信号，[Ctrl+z]生成SIGTSTP信号

• 硬件异常：算术异常SIGFPE，非法指令SIGILL，内存访问违规SIGSEGV

• C程序：生成信号的函数，如alarm生成SIGALRM

• 其他：SIGCHILD通知父进程子进程死亡，SIGTIN阻止后台作业读取终端



信号处理机制：

• 信号发送给进程时，**内核**在**进程表**中设置该信号的**掩码字段**

• 进程检查进程表中的该字段，然后检查相应的**信号处置表**

• 根据信号处置表对信号**进行处理**

• 如果处理方式是**捕获信号，则挂起自身，调用信号处理器**

• **当处理器返回时，进程恢复执行**



• sigaction: 指定信号处理器

• alarm: 设定一个计时器，经过一定时间后生成SIGALRM信号

• pause: 阻塞程序执行，直到接收到信号为止

• kill: 向进程发送一个信号



`sigaction` 是一个用于设置和获取信号处理器（信号处理函数）的系统调用。它可以用来捕获和处理不同类型的信号。以下是 `sigaction` 的用法示例：

```c
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

// 自定义信号处理函数
void customHandler(int signum) {
    printf("收到信号 %d\n", signum);
}

int main() {
    struct sigaction new_action, old_action;

    // 设置新的信号处理函数
    new_action.sa_handler = customHandler;
    sigemptyset(&new_action.sa_mask);
    new_action.sa_flags = 0;

    // 注册自定义信号处理函数（例如，捕获 SIGINT 信号）
    if (sigaction(SIGINT, &new_action, &old_action) < 0) {
        perror("sigaction");
        return 1;
    }

    // 生成 SIGINT 信号
    printf("按下 Ctrl+C 发送 SIGINT 信号\n");
    while (1) {
        // 无限循环等待信号
    }

    return 0;
}
```

在这个示例中：

1. 我们首先定义了一个自定义的信号处理函数 `customHandler`，它将在捕获信号时被调用。

2. 使用 `struct sigaction` 结构来设置新的信号处理函数。我们使用 `sigaction` 来注册自定义信号处理函数，这里我们捕获了 `SIGINT`（Ctrl+C）信号。

3. 然后，我们在 `main` 函数中生成 `SIGINT` 信号。当您按下 Ctrl+C 时，将触发 `SIGINT` 信号，并调用我们自定义的处理函数 `customHandler`。

通过这个示例，您可以了解如何使用 `sigaction` 来注册自定义的信号处理函数以捕获和处理特定信号。在实际应用中，您可以根据需要注册不同的信号处理函数来处理各种类型的信号。



在同一个进程中命名管道是单向的

• 不能以O_RDWR方式打开命名管道



• 以阻塞方式打开的管道，只有在管道另一端有操作时才会继续执行读/写操作

• 以非阻塞方式打开的管道，会立即执行读/写操作（有可能失败）



无名管道（Anonymous Pipe）和命名管道（Named Pipe，也称为FIFO）都是用于进程间通信的机制，但它们有一些不同之处。以下是无名管道和命名管道的示例以及它们的特点：

**无名管道（Anonymous Pipe）示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int pipe_fd[2];
    char buffer[20];
    pid_t pid;

    // 创建无名管道
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // 创建子进程
    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // 子进程写入数据到管道
        close(pipe_fd[0]);  // 关闭管道读取端
        write(pipe_fd[1], "Hello, parent!", 14);
        close(pipe_fd[1]);  // 关闭管道写入端
    } else {
        // 父进程从管道中读取数据
        close(pipe_fd[1]);  // 关闭管道写入端
        read(pipe_fd[0], buffer, sizeof(buffer));
        printf("父进程收到消息：%s\n", buffer);
        close(pipe_fd[0]);  // 关闭管道读取端
    }

    return 0;
}
```

这个示例中，父子进程通过无名管道进行通信。父进程创建了一个管道，并生成一个子进程。子进程向管道写入数据，而父进程从管道中读取数据。

**命名管道（Named Pipe）示例：**

```c
// FIFO_read.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    char buffer[20];
    int fd;

    // 打开命名管道进行读取
    mkfifo("myfifo", 0666);
    fd = open("myfifo", O_RDONLY);

    read(fd, buffer, sizeof(buffer));
    printf("从命名管道中读取到消息：%s\n", buffer);
 
    close(fd);

    return 0;
}
```

```c
// FIFO_write.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    int fd;

    // 打开命名管道进行写入
    fd = open("myfifo", O_WRONLY);

    write(fd, "Hello, FIFO!", 12);

    close(fd);

    return 0;
}
```

在这个示例中，我们创建了一个命名管道（FIFO），一个进程向管道写入消息，而另一个进程从管道中读取消息。需要注意的是，两个进程必须使用相同的命名管道文件名来打开管道进行通信。

无名管道适用于同一台计算机上的进程间通信，而命名管道适用于不同计算机上的进程间通信或不同时间启动的进程间通信。





**共享内存是在两个正在运行的进程之间共享和传递数据的一种非常有效的方式**

 注意：共享内存并未提供同步保护机制





线程是**进程内**的一个**执行单元**或一个**可调度实体**

一个进程中可以有多个不同的线程，同一个进程下的线程共享进程拥有

的资源

**• 地址空间**

**• 文件系统资源**

**• 文件描述符和信号处理程序**

线程按其调度者分为用户线程和内核线程

• 用户线程：对用户可见，其调度算法和调度过程全部由用户决定

• 内核线程：由操作系统管理，对用户不可见

• 用户线程可与内核线程实现一对一、多对一、多对多的关联



线程和进程

• 进程是系统中程序执行和资源分配的基本单位。每个进程有自己的数据段、代码段等。

• 线程是在进程的内存空间中并发执行的多个控制流，他们共享一个进程的资源。

• 因为线程和进程比起来很小，花费更少的CPU资源，也叫轻进程。



 \#include <pthread.h>



线程的创建、退出和属性设置是多线程编程中重要的概念。以下是关于线程创建、退出和属性设置的示例以及相应的解释：

**线程创建示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *thread_function(void *arg) {
    int *thread_arg = (int *)arg;
    printf("新线程收到参数：%d\n", *thread_arg);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id;
    int thread_arg = 42;

    if (pthread_create(&thread_id, NULL, thread_function, &thread_arg) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(thread_id, NULL);

    printf("主线程结束\n");

    return 0;
}
```

在这个示例中，我们使用 `pthread_create` 创建了一个新线程，并传递了一个参数 `42` 给新线程。新线程执行 `thread_function` 函数，打印接收到的参数，并使用 `pthread_exit` 退出。

**线程退出示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *thread_function(void *arg) {
    int *thread_arg = (int *)arg;
    printf("新线程收到参数：%d\n", *thread_arg);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id;
    int thread_arg = 42;

    if (pthread_create(&thread_id, NULL, thread_function, &thread_arg) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(thread_id, NULL);

    printf("主线程结束\n");

    return 0;
}
```

在这个示例中，与前一个示例相同，新线程执行 `thread_function` 函数，接收参数并使用 `pthread_exit` 退出。主线程使用 `pthread_join` 等待新线程结束。

**线程属性设置示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *thread_function(void *arg) {
    // 新线程的工作
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id;
    pthread_attr_t attr;
    int thread_arg = 42;

    // 初始化线程属性
    pthread_attr_init(&attr);

    // 设置线程为分离属性
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    if (pthread_create(&thread_id, &attr, thread_function, &thread_arg) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // 不需要再使用pthread_join等待新线程结束

    // 销毁线程属性
    pthread_attr_destroy(&attr);

    printf("主线程结束\n");

    return 0;
}
```

在这个示例中，我们初始化了线程属性，并设置了线程为分离属性（`PTHREAD_CREATE_DETACHED`）。这意味着不需要使用 `pthread_join` 等待新线程结束，新线程会在自己结束时自动释放资源。

通过这些示例，您可以了解如何使用 `pthread_create` 创建线程，使用 `pthread_exit` 退出线程，以及如何设置线程属性来控制线程的行为。



并发执行的线程之间共享数据、文件等资源

由于CPU调度顺序的不确定，对共享数据的修改也变得不确定

因此，在操作共享数据的线程之间需要一个**互斥**机制

确保在任何时刻最多只有一个线程访问共享资源

多个线程在执行次序上的协调机制称为线程**同步**机制



 **同步互斥机制**

**• 互斥锁**

**• 条件变量**

**• 信号量**



互斥锁机制

• 一个互斥锁变量，**只有两个状态，锁定和非锁定**

• 线程在**访问临界区**时**必须获得互斥锁**

• 被互斥锁锁住的操作**不会被其他线程打断**

• 线程在**离开临界区时释放互斥锁**

• 若线程在请求互斥锁时，该锁已被其他线程获得，**则该线程阻塞**



下面是关于互斥锁的初始化、加锁、尝试加锁、释放锁和销毁的示例，以及相应的说明：

**互斥锁初始化示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int main() {
    pthread_mutex_t mutex;

    // 初始化互斥锁
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("pthread_mutex_init");
        exit(EXIT_FAILURE);
    }

    // 在这里可以使用互斥锁进行线程同步操作

    // 销毁互斥锁
    pthread_mutex_destroy(&mutex);

    return 0;
}
```

在这个示例中，我们使用 `pthread_mutex_init` 初始化互斥锁。如果初始化成功，我们可以在后续代码中使用它进行线程同步操作。最后，我们使用 `pthread_mutex_destroy` 销毁互斥锁。

**线程加锁和释放锁示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex;

void *thread_function(void *arg) {
    pthread_mutex_lock(&mutex);

    // 在这里执行需要互斥的操作

    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id1, thread_id2;

    // 初始化互斥锁
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("pthread_mutex_init");
        exit(EXIT_FAILURE);
    }

    // 创建线程并执行加锁和释放锁操作
    pthread_create(&thread_id1, NULL, thread_function, NULL);
    pthread_create(&thread_id2, NULL, thread_function, NULL);

    // 等待线程结束
    pthread_join(thread_id1, NULL);
    pthread_join(thread_id2, NULL);

    // 销毁互斥锁
    pthread_mutex_destroy(&mutex);

    return 0;
}
```

在这个示例中，我们创建了两个线程，它们分别调用 `pthread_mutex_lock` 来获取互斥锁，执行需要互斥的操作，然后使用 `pthread_mutex_unlock` 来释放互斥锁。

**线程尝试加锁示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex;

void *thread_function(void *arg) {
    if (pthread_mutex_trylock(&mutex) == 0) {
        // 成功获取锁
        // 在这里执行需要互斥的操作
        pthread_mutex_unlock(&mutex);
    } else {
        // 未能获取锁
        printf("线程无法获取锁\n");
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id1, thread_id2;

    // 初始化互斥锁
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("pthread_mutex_init");
        exit(EXIT_FAILURE);
    }

    // 创建线程并执行尝试加锁操作
    pthread_create(&thread_id1, NULL, thread_function, NULL);
    pthread_create(&thread_id2, NULL, thread_function, NULL);

    // 等待线程结束
    pthread_join(thread_id1, NULL);
    pthread_join(thread_id2, NULL);

    // 销毁互斥锁
    pthread_mutex_destroy(&mutex);

    return 0;
}
```

在这个示例中，我们创建了两个线程，它们尝试使用 `pthread_mutex_trylock` 获取互斥锁。如果获取成功，它们执行需要互斥的操作，然后释放锁。如果获取失败，它们输出一条消息表示无法获取锁。

通过这些示例，您可以了解如何初始化、加锁、尝试加锁、释放锁和销毁互斥锁，以实现线程之间的同步。





条件变量机制

• 一个线程需要频繁读取某个共享变量状态时，需要**频繁调用互斥锁，资源消耗量较大**

• 条件变量机制可以**阻塞一个线程，将其放入一个等待队列**，**直到收到其他线程的信号唤醒**

• 可以**避免对共享变量的频繁访问**，而是**在满足条件时唤醒线程进行操作**

• 由于等待队列**也是一个需要竞争的共享资源**，因此**条件变量需要互斥锁保护**

• 在调用条件变量阻塞线程前，**需要锁定互斥锁，并在阻塞线程后释放互斥锁，以避免死锁**

• **当收到信号被唤醒时，重新锁定互斥锁**



下面是关于条件变量的初始化、阻塞线程、唤醒线程和释放条件变量的示例以及相应的说明：

**条件变量初始化示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex;
pthread_cond_t condition;

int shared_data = 0;

void *producer(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        shared_data++; // 生产数据
        printf("生产者生产了数据：%d\n", shared_data);
        pthread_cond_signal(&condition); // 唤醒消费者
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    pthread_exit(NULL);
}

void *consumer(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        while (shared_data == 0) {
            // 等待条件变量被唤醒
            pthread_cond_wait(&condition, &mutex);
        }
        printf("消费者消费了数据：%d\n", shared_data);
        shared_data--; // 消费数据
        pthread_mutex_unlock(&mutex);
        sleep(2);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t producer_thread, consumer_thread;

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);

    return 0;
}
```

在这个示例中，我们使用条件变量实现了一个简单的生产者-消费者模型。生产者线程通过 `pthread_cond_signal` 唤醒消费者线程，当共享数据可用时。消费者线程在条件不满足时通过 `pthread_cond_wait` 阻塞等待，直到条件变量被唤醒。

通过这个示例，您可以了解如何使用条件变量来实现线程之间的同步和通信。





信号量机制

• 信号量是解决线程同步与互斥的最重要机制之一，**也叫P/V操作**

• PV操作是**对整数计数器信号量sem的操作**

• **一次P操作使sem减一，一次V操作使sem加一**

• 用于互斥时，**几个进程（或线程）设置一个信号量sem**

• 用于同步时，**往往设置多个信号量，并安排不同的值来实现它们之间的**顺序执行

下面是关于信号量的初始化、P操作、V操作和销毁的示例以及相应的说明：

**信号量初始化示例：**

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

sem_t semaphore;

void *thread_function(void *arg) {
    while (1) {
        sem_wait(&semaphore); // 等待信号量减一
        // 执行需要同步的操作
        printf("线程执行了同步操作\n");
        sem_post(&semaphore); // 信号量加一，唤醒其他线程
        sleep(1);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_id1, thread_id2;

    // 初始化信号量
    if (sem_init(&semaphore, 0, 1) != 0) {
        perror("sem_init");
        exit(EXIT_FAILURE);
    }

    // 创建线程并执行同步操作
    pthread_create(&thread_id1, NULL, thread_function, NULL);
    pthread_create(&thread_id2, NULL, thread_function, NULL);

    // 等待线程结束
    pthread_join(thread_id1, NULL);
    pthread_join(thread_id2, NULL);

    // 销毁信号量
    sem_destroy(&semaphore);

    return 0;
}
```

在这个示例中，我们使用信号量 `semaphore` 来实现线程之间的同步。线程在执行需要同步的操作之前使用 `sem_wait` 函数等待信号量减一，然后在操作完成后使用 `sem_post` 函数将信号量加一，唤醒其他线程。

**注意**：在 `sem_init` 中，我们将 `pshared` 参数设为 0，表示信号量只在进程内的线程间共享。如果将其设为非零值，将允许进程间的共享。

通过这个示例，您可以了解如何使用信号量来实现线程之间的同步和互斥。



**TCP UDP的区别 最大不同是什么**

TCP与UDP是传输层的两种数据传输协议，**都基于IP地址和端口**

TCP: (Transmission Control Protocol)

• 面向连接的传输协议

• 可靠性高

• 传输过程复杂，占用网络资源较多

UDP: (User Datagram Protocol)

• 不面向连接的传输协议

• 可靠性差

• 传输效率高





下表总结了TCP和UDP以及Socket的主要特点：

| 特点           | TCP                                                          | UDP                                            | Socket                                   |
| -------------- | ------------------------------------------------------------ | ---------------------------------------------- | ---------------------------------------- |
| 传输层协议类型 | 面向连接                                                     | 面向无连接                                     | -                                        |
| 可靠性         | 高                                                           | 低                                             | -                                        |
| 传输效率       | 相对较低                                                     | 相对较高                                       | -                                        |
| 连接建立       | 三次握手建立连接                                             | 无连接建立                                     | -                                        |
| 数据有序性     | 有，按序传输                                                 | 无序，数据包之间独立                           | -                                        |
| 错误处理       | 自动重传和错误检测                                           | 不提供错误检测和重传                           | -                                        |
| 通信模型       | 客户端-服务器模型                                            | 客户端-服务器模型                              | -                                        |
| 数据包大小限制 | 有，数据包大小受限制                                         | 无限制，更适合大型数据传输                     | -                                        |
| 用途           | 文件传输、网页浏览、电子邮件                                 | 视频流、音频流、在线游戏                       | 用于标识网络通信中的进程和通信目标的描述 |
| 常用Socket函数 | `socket()`, `bind()`, `connect()`, `accept()`, `send()`, `recv()` | `socket()`, `bind()`, `sendto()`, `recvfrom()` | -                                        |

这个表格总结了TCP和UDP协议的一些关键特点以及Socket的用途。根据应用程序的需求和通信要求，可以选择适当的协议来实现网络通信。





是的，您说得对。在网络通信中，主机名和IP地址以及端口号一起唯一确定了一个通信对象。让我们更详细地解释一下：

1. **IP地址（Internet Protocol Address）：** IP地址是分配给每个连接到互联网的设备的唯一标识符。它们可以是IPv4地址（如 "192.168.1.1"）或IPv6地址（如 "2001:0db8:85a3:0000:0000:8a2e:0370:7334"）。IP地址用于在网络上识别设备的位置，使数据包能够正确地路由到目的地。

2. **端口号：** 端口号是一个16位的数字，用于标识在一个设备上运行的不同网络服务或应用程序。端口号从0到65535，其中0到1023通常是保留端口，用于一些众所周知的服务（例如，HTTP默认使用端口80）。端口号的组合与IP地址一起形成了一个套接字（Socket），它是一个网络通信的终点。

3. **主机名：** 主机名是一个易于记忆的字符串，用于代替IP地址来标识设备。主机名通过DNS（Domain Name System）解析为相应的IP地址。这使得用户可以使用有意义的名称而不是数字IP地址来访问设备。例如，"www.example.com"是一个主机名，它可以解析为一个或多个IP地址。

综合考虑，一个通信对象可以用以下方式唯一确定：
- 目标设备的IP地址
- 目标设备上运行的特定服务或应用程序的端口号

这个组合确保了数据包能够正确地发送到目标设备上的正确服务或应用程序。主机名通常用于方便人们记忆和访问，但最终还是需要将其解析为IP地址和端口号来进行实际通信。
