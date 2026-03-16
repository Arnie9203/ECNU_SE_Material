#!/bin/bash

# 检查参数数量
if [ "$#" -ne 2 ]; then
    echo "使用方法: $0 <dir1> <dir2>"
    exit 1
fi

dir1=$1
dir2=$2

# 检查目录是否存在
if [ ! -d "$dir1" ] || [ ! -d "$dir2" ]; then
  echo "指定的目录不存在。"
  exit 1
fi

# 清空或创建record文件
> record

# 遍历dir2中的文件
for file2 in "$dir2"/*; do
  # 提取文件名
  filename=$(basename "$file2")
  
  # 检查文件是否在dir1中存在
  if [ ! -e "$dir1/$filename" ]; then
    # 复制文件到dir1
    cp "$file2" "$dir1"
    # 记录复制操作
    echo "复制文件 $filename 到 $dir1" >> record 
  elif [ "$file2" -nt "$dir1/$filename" ]; then
    # 更新文件到dir1
    cp "$file2" "$dir1"
    # 记录复制操作
    echo "复制文件 $filename 到 $dir1" >> record 
  fi
done

echo "文件比较和复制完成。"

exit 0