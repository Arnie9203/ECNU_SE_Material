#!/bin/bash

# 检查参数数量
if [ "$#" -ne 1 ]; then
    echo "使用方法: $0 <文件或目录>"
    exit 1
fi

file_or_dir=$1

# 检查文件或目录是否存在
if [ ! -e "$file_or_dir" ]; then
    echo "错误: $file_or_dir 不存在"
    exit 1
fi

# 若参数为文件
if [ -f "$file_or_dir" ]; then
    # 检查是否为压缩文件
    if [[ "$file_or_dir" == *.tar.gz ]]; then
        # 检查同名文件是否存在
        if [ ! -e "${file_or_dir%.tar.gz}" ]; then
            tar -xzvf "$file_or_dir"
        else
            echo "错误: 同名文件或目录已存在"
        fi
    # 如果是普通文件
    else
        cat "$file_or_dir"
    fi

# 若参数为目录
elif [ -d "$file_or_dir" ]; then
    # 检查同名压缩文件是否存在
    if [ ! -e "$file_or_dir.tar.gz" ]; then
        tar -czvf "$file_or_dir.tar.gz" "$file_or_dir"
    else
        echo "错误: 同名压缩文件已存在"
    fi
fi

exit 0