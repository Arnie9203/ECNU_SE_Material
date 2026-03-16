#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>
#include <string.h>
#include "odd_even_sort.h"

// 进程 ID
int process_id;
// 总进程数
int total_processes;
// 每个进程处理的元素数量
int elements_per_process;
// 计时开始和结束时间
double start_time, end_time;
// 总元素数量
const int TOTAL_ELEMENTS = 100000;
// 无穷大值，用于填充不满元素部分
const float INFINITY_VAL = DBL_MAX;

int main(int argc, char* argv[]) {
    // 生成随机数据并保存到文件
    generate_data();

    // 初始化 MPI 环境
    MPI_Init(&argc, &argv);
    // 获取当前进程的 ID
    MPI_Comm_rank(MPI_COMM_WORLD, &process_id);
    // 获取总进程数
    MPI_Comm_size(MPI_COMM_WORLD, &total_processes);
    // 主进程 ID
    int master_node = 0;
    // 全局数据存储池
    float* global_data = NULL;

    // 主进程处理数据初始化和分发
    if (process_id == master_node) {
        // 计算需要填充的无穷大值个数
        int padding = total_processes - TOTAL_ELEMENTS % total_processes;
        // 分配全局数据存储池的内存
        global_data = (float*)malloc((TOTAL_ELEMENTS + padding) * sizeof(float));
        // 从文件中读取数据
        read_data(global_data, TOTAL_ELEMENTS);

        // 记录开始时间
        start_time = MPI_Wtime();

        // 如果只有一个进程，直接进行奇偶排序
        if (total_processes == 1) {
            odd_even_sort(global_data, TOTAL_ELEMENTS);
            // 记录结束时间
            end_time = MPI_Wtime();
            // 输出排序时间
            printf("Sequential time: %f\n", end_time - start_time);
            // 终止 MPI 环境
            MPI_Finalize();
            // 将排序结果写入文件
            write_result(global_data, TOTAL_ELEMENTS);
            // 释放内存
            free(global_data);
            return 0;
        }
        // 填充无穷大值，使总元素数量可以整除
        for (int i = 0; i < padding; ++i)
            global_data[TOTAL_ELEMENTS + i] = INFINITY_VAL;
        // 计算每个进程处理的元素数量
        elements_per_process = (TOTAL_ELEMENTS + padding) / total_processes;
    }

    // 记录并行开始时间
    start_time = MPI_Wtime();

    // 广播每个进程处理的元素数量
    MPI_Bcast(&elements_per_process, 1, MPI_INT, master_node, MPI_COMM_WORLD);
    // 分配每个进程的本地数据存储
    float* local_data = (float*)malloc(elements_per_process * sizeof(float));
    // 将全局数据分发给所有进程
    MPI_Scatter(global_data, elements_per_process, MPI_FLOAT, local_data, elements_per_process, MPI_FLOAT, master_node, MPI_COMM_WORLD);

    // 对每个进程的数据进行初步排序
    odd_even_sort(local_data, elements_per_process);
    // 并行归并排序
    parallel_merge_sort(local_data);

    // 收集所有进程排序后的数据
    MPI_Gather(local_data, elements_per_process, MPI_FLOAT, global_data, elements_per_process, MPI_FLOAT, master_node, MPI_COMM_WORLD);

    // 主进程将结果写入文件
    if (process_id == master_node) {
        write_result(global_data, TOTAL_ELEMENTS);
    }

    // 记录并行结束时间
    end_time = MPI_Wtime();

    // 输出总排序时间
    if (process_id == master_node)
        printf("Number of processes: %d Time: %f\n", total_processes, end_time - start_time);

    // 释放内存
    free(global_data);
    free(local_data);

    // 终止 MPI 环境
    MPI_Finalize();
    return 0;
}

// 将排序结果写入文件
int write_result(float arr[], int num_elements) {
    FILE *outfile = fopen("outputData.txt", "w");
    if (!outfile) {
        printf("Error writing to outputData.txt\n");
        return 1;
    }
    for (int i = 0; i < TOTAL_ELEMENTS; i++) {
        fprintf(outfile, "%f\n", arr[i]);
    }
    fclose(outfile);
    return 0;
}

// 生成随机数据并保存到文件
void generate_data() {
    FILE *outfile = fopen("inputData.txt", "w");
    if (!outfile) {
        printf("Error writing to inputData.txt\n");
        exit(1);
    }
    // 使用固定种子值，确保每次生成相同的随机数
    srand(12345);
    float number;
    for (int i = 0; i < TOTAL_ELEMENTS; i++) {
        number = (rand() % 100000) / 25.0;
        fprintf(outfile, "%f\n", number);
    }
    fclose(outfile);
}

// 从文件中读取数据
int read_data(float arr[], int num_elements) {
    FILE *infile = fopen("inputData.txt", "r");
    if (!infile) {
        printf("Error reading from inputData.txt\n");
        return 1;
    }
    int index = 0;
    while (fscanf(infile, "%f", &arr[index]) != EOF && index < num_elements) {
        index++;
    }
    fclose(infile);
    return 0;
}

// 奇偶排序
void odd_even_sort(float arr[], int num_elements) {
    int phase, i;
    float temp;
    for (phase = 0; phase < num_elements; phase++) {
        if (phase % 2 == 0) {
            for (i = 1; i < num_elements; i += 2) {
                if (arr[i - 1] > arr[i]) {
                    temp = arr[i];
                    arr[i] = arr[i - 1];
                    arr[i - 1] = temp;
                }
            }
        } else {
            for (i = 1; i < num_elements - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                }
            }
        }
    }
}

// 并行归并排序
void parallel_merge_sort(float* local_data) {
    MPI_Status status;
    int left_neighbor = process_id - 1, right_neighbor = process_id + 1;
    if (left_neighbor < 0) left_neighbor = MPI_PROC_NULL;
    if (right_neighbor > total_processes - 1) right_neighbor = MPI_PROC_NULL;

    float* buffer = (float*)malloc(elements_per_process * sizeof(float));
    float* tmp = (float*)malloc(2 * elements_per_process * sizeof(float));
    int sorted = 0;
    int flag = 0;

    while (!flag) {
        sorted = 1;
        if (process_id % 2 == 0) {
            MPI_Sendrecv_replace(local_data, elements_per_process, MPI_FLOAT, left_neighbor, 0, left_neighbor, 0, MPI_COMM_WORLD, &status);
        } else if (right_neighbor != MPI_PROC_NULL) {
            MPI_Recv(buffer, elements_per_process, MPI_FLOAT, right_neighbor, 0, MPI_COMM_WORLD, &status);
            merge_sort(local_data, buffer, tmp, &sorted);
            MPI_Send(buffer, elements_per_process, MPI_FLOAT, right_neighbor, 0, MPI_COMM_WORLD);
        }

        if (process_id % 2 == 1) {
            MPI_Sendrecv_replace(local_data, elements_per_process, MPI_FLOAT, left_neighbor, 0, left_neighbor, 0, MPI_COMM_WORLD, &status);
        } else if (right_neighbor != MPI_PROC_NULL) {
            MPI_Recv(buffer, elements_per_process, MPI_FLOAT, right_neighbor, 0, MPI_COMM_WORLD, &status);
            merge_sort(local_data, buffer, tmp, &sorted);
            MPI_Send(buffer, elements_per_process, MPI_FLOAT, right_neighbor, 0, MPI_COMM_WORLD);
        }

        MPI_Allreduce(&sorted, &flag, 1, MPI_INT, MPI_LAND, MPI_COMM_WORLD);
    }

    free(tmp);
    free(buffer);
}

// 归并排序
void merge_sort(float* local_data, float* buffer, float* tmp, int* sorted) {
    int i = 0, j = 0, k = 0;
    while (i != elements_per_process && j != elements_per_process) {
        if (local_data[i] <= buffer[j]) {
            tmp[k++] = local_data[i++];
        } else {
            tmp[k++] = buffer[j++];
        }
    }
    if (j != 0) *sorted = 0;
    if (i != elements_per_process) {
        while (k != 2 * elements_per_process) tmp[k++] = local_data[i++];
    }
    if (j != elements_per_process) {
        while (k != 2 * elements_per_process) tmp[k++] = buffer[j++];
    }
    memcpy(local_data, tmp, elements_per_process * sizeof(float));
    memcpy(buffer, tmp + elements_per_process, elements_per_process * sizeof(float));
}
