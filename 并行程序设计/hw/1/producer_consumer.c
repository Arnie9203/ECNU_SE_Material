#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <string.h>

const int MAX_FILES = 16;
const int MAX_CHAR = 500;

struct Node {
   char* data;
   struct Node* next;
};

void Usage(char* prog_name);
void Prod_cons(int prod_count, int cons_count, FILE* files[], int file_count, FILE* output_file);
void Get_files(FILE* files[], int* file_count_p);
void Read_file(FILE* file, struct Node** queue_head, struct Node** queue_tail, int my_rank);
void Enqueue(char* line, struct Node** queue_head, struct Node** queue_tail);
struct Node* Dequeue(struct Node** queue_head, struct Node** queue_tail, int my_rank);
void Tokenize(char* data, int my_rank, FILE* output_file);
void Print_queue(int my_rank, struct Node* queue_head);
 

int main(int argc, char* argv[]) {
    int   prod_count, cons_count;
    FILE* files[MAX_FILES];
    FILE* output_file;
    int   file_count;

    // 检查命令行参数的数量是否为3
    if (argc != 3) {
        Usage(argv[0]);
        return 1; // 使用return 1表示错误退出
    }

    // 将命令行参数转换为整数
    prod_count = strtol(argv[1], NULL, 10);
    cons_count = strtol(argv[2], NULL, 10);

    // 获取文件列表
    Get_files(files, &file_count);

    // 打开输出文件
    output_file = fopen("files/consumer.txt", "w");
    if (output_file == NULL) {
        fprintf(stderr, "Can't open output files/consumer.txt\n");
        return 1; // 使用return 1表示错误退出
    }

    // 调用生产者-消费者函数
    Prod_cons(prod_count, cons_count, files, file_count, output_file);

    // 关闭输出文件
    fclose(output_file);

    return 0;
}



void Usage(char* prog_name) {
   fprintf(stderr, "usage: %s <producer count> <consumer count>\n", 
         prog_name);
   exit(0);
}  


// 获取文件函数
void Get_files(FILE* files[], int* file_count_p) {   
   int i = 0;  // 文件计数器
   char filename[MAX_CHAR];  // 文件名缓冲区
   char filepath[MAX_CHAR + 10];  // 文件路径缓冲区，增加足够的空间来存储路径
   
   // 从标准输入读取文件名，直到遇到EOF
   while (scanf("%s", filename) != -1) {
      // 构建完整的文件路径
      snprintf(filepath, sizeof(filepath), "files/%s", filename);  // 添加路径前缀
      // 打开文件并将文件指针存储在files数组中
      files[i] = fopen(filepath, "r");

      // 检查文件是否成功打开
      if (files[i] == NULL) {
         fprintf(stderr, "Can't open %s\n", filepath);
         fprintf(stderr, "Quitting . . . \n");
         exit(-1);  // 打开文件失败，退出程序
      }
      i++;  // 增加文件计数器
   }
   *file_count_p = i;  // 将文件数量存储在file_count_p指向的内存中
}


// 生产者-消费者函数
void Prod_cons(int prod_count, int cons_count, FILE* files[], int file_count, FILE* output_file) {
   int thread_count = prod_count + cons_count;  // 总线程数
   struct Node* queue_head = NULL;  // 队列头指针
   struct Node* queue_tail = NULL;  // 队列尾指针
   int prod_done_count = 0;  // 已完成的生产者计数

   // 并行区域，使用OpenMP创建线程
#  pragma omp parallel num_threads(thread_count) default(none) \
      shared(file_count, queue_head, queue_tail, files, prod_count, \
            cons_count, prod_done_count, output_file)
   {
      int my_rank = omp_get_thread_num();  // 获取当前线程号
      int f;

      // 生产者线程
      if (my_rank < prod_count) {
         // 分配文件给生产者线程读取
         for (f = my_rank; f < file_count; f += prod_count) {
            printf("Thread %d > reading file %d\n", my_rank, f);
            Read_file(files[f], &queue_head, &queue_tail, my_rank);
         }
#        pragma omp atomic
         prod_done_count++;  // 原子操作，增加已完成的生产者计数
      } else {  // 消费者线程
         struct Node* tmp_node;

         // 当生产者尚未完成或队列不为空时，持续从队列中取出节点
         while (prod_done_count < prod_count || queue_head != NULL) {
            tmp_node = Dequeue(&queue_head, &queue_tail, my_rank);
            if (tmp_node != NULL) {
               printf("Thread %d > dequeued node\n", my_rank);
               Tokenize(tmp_node->data, my_rank, output_file);
               free(tmp_node->data);
               free(tmp_node);
            }
         }

         // 最后一次处理队列中的剩余节点
         while (queue_head != NULL) {
            tmp_node = Dequeue(&queue_head, &queue_tail, my_rank);
            if (tmp_node != NULL) {
               printf("Thread %d > dequeued node (final pass)\n", my_rank);
               Tokenize(tmp_node->data, my_rank, output_file);
               free(tmp_node->data);
               free(tmp_node);
            }
         }
      }
   }
}

// 读取文件并将其内容加入队列的函数
void Read_file(FILE* file, struct Node** queue_head, struct Node** queue_tail, int my_rank) {
   // 为读取的行分配内存
   char* line = malloc(MAX_CHAR * sizeof(char));
   if (line == NULL) {
       // 如果内存分配失败，打印错误信息并退出
       fprintf(stderr, "Thread %d > malloc failed\n", my_rank);
       exit(-1);
   }

   // 从文件中读取每一行
   while (fgets(line, MAX_CHAR, file) != NULL) {
      // 打印读取的行内容
      printf("Thread %d > read line: %s", my_rank, line);
      // 将读取的行加入队列
      Enqueue(line, queue_head, queue_tail);
      // 为下一次读取分配新的内存
      line = malloc(MAX_CHAR * sizeof(char));
      if (line == NULL) {
          // 如果内存分配失败，打印错误信息并退出
          fprintf(stderr, "Thread %d > malloc failed\n", my_rank);
          exit(-1);
      }
   }

   // 释放最后一次分配但未使用的内存
   free(line);
   // 关闭文件
   fclose(file);
}

// 将新行加入队列的函数
void Enqueue(char* line, struct Node** queue_head, struct Node** queue_tail) {
   struct Node* tmp_node = NULL;

   // 为新节点分配内存
   tmp_node = malloc(sizeof(struct Node));
   if (tmp_node == NULL) {
       // 如果内存分配失败，打印错误信息并退出
       fprintf(stderr, "malloc failed\n");
       exit(-1);
   }

   // 设置新节点的数据和下一节点指针
   tmp_node->data = line;
   tmp_node->next = NULL;

   // 使用OpenMP的临界区保护队列的更新操作
#  pragma omp critical
   {
      if (*queue_tail == NULL) { // 如果队列为空
         *queue_head = tmp_node;  // 设置队列头为新节点
         *queue_tail = tmp_node;  // 设置队列尾为新节点
      } else {
         (*queue_tail)->next = tmp_node;  // 将新节点添加到队列尾
         *queue_tail = tmp_node;  // 更新队列尾指针
      }
   }
}


// 从队列中取出节点的函数
struct Node* Dequeue(struct Node** queue_head, struct Node** queue_tail, int my_rank) {
   struct Node* tmp_node = NULL;

   // 如果队列头为空，返回NULL
   if (*queue_head == NULL)
      return NULL;

   // 使用OpenMP的临界区保护队列的更新操作
#  pragma omp critical
   {
      if (*queue_head != NULL) {
         tmp_node = *queue_head;  // 保存队列头节点
         *queue_head = (*queue_head)->next;  // 更新队列头指针
         if (*queue_head == NULL) {
            *queue_tail = NULL;  // 如果队列为空，更新队列尾指针
         }
      }
   }
   
   return tmp_node;  // 返回取出的节点
}

// 对数据进行分词的函数
void Tokenize(char* data, int my_rank, FILE* output_file) {
   char* my_token;
   char* saveptr;

   // 使用strtok_r函数进行线程安全的字符串分词
   my_token = strtok_r(data, " \t\n", &saveptr);
   while (my_token != NULL) {
#      pragma omp critical
      {
         // 打印并写入分词结果
         fprintf(output_file, "Thread %d token: %s\n", my_rank, my_token);
         printf("Thread %d token: %s\n", my_rank, my_token);
      }
      // 获取下一个分词
      my_token = strtok_r(NULL, " \t\n", &saveptr);
   }
}

// 打印队列内容的函数
void Print_queue(int my_rank, struct Node* queue_head) {
   struct Node* curr_p = queue_head;

   printf("Thread %d > queue = \n", my_rank);
#  pragma omp critical
   {
      // 遍历队列并打印每个节点的数据
      while (curr_p != NULL) {
         printf("%s", curr_p->data);
         curr_p = curr_p->next;
      }
      printf("\n");
   }
}
