#! /bin/bash

# 通过/etc/group文件获取组名，打印GROUPNAME的版本

# 去掉/etc/passwd文件中的注释行，将结果存储到临时文件中
cat /etc/passwd | sed '/^#/d' > tmp.out


awk -F ':' '
    BEGIN {
        # 通过/etc/group文件获取组名
        while ((getline < "/etc/group") > 0) {
            split($0, a, ":");
            groupName[a[3]] = a[1];
        }

        # 打印标题和表头
        printf "List of Users\n";
        printf "--------------------------------------------------------------------------------------\n"
        printf "%-30s | %-30s | %-20s\n","USERNAME","GROUPNAME","SHELL PATH";
        printf "-------------------------------+--------------------------------+---------------------\n"
    }

    # NR>FNR表示第一个文件已经读完，FNR表示当前文件的行号，NR表示总行号
    NR > FNR {
        count[$7]++;
        printf "%-30s | %-30s | %-20s\n", $1, groupName[$4], $7
    }

    # 打印统计信息
    END {
        printf "--------------------------------------------------------------------------------------\n"
        printf "Shell Counter:\n"
        for (path in count) {
            printf "The shell %s appeared %s time(s).\n", path, count[path];
        }
    }
' /etc/group tmp.out > awk1.out;
echo "Done! Go see awk1.out."
rm tmp.out
