#!/bin/bash

# 由用户输入一组数（以end表示输入结束），输出这些数的和，结果保留2位小数。要求使用函数做输入类型检查，并给出错误提示信息。

sum=0;

while true; do
    read -p "请输入一个数字（输入end结束）: " input

    # 检查输入是否为end，如果是则退出循环
    if [ "$input" = "end" ]; then
        break
    fi

    # 使用正则表达式检查输入是否为数字
    if ! [[ $input =~ ^-?[0-9]+(\.[0-9]+)?$ ]]; then
        echo "错误：无效的输入，请输入一个数字。"
        continue
    fi

    # 将输入转换为浮点数并累加到总和中
    sum=$(echo "scale=2; $sum + $input" | bc)
done

# 输出结果保留两位小数
printf "总和为：%.2f\n" $sum

exit 0