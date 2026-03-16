## 梯形积分

```c
#include <stdio.h>
#include <string.h>
#include <mpi.h>

double Trap(double left_endpt, double right_endpt, int trap_count, double base_len);
double func(double x);

int main() {
    int my_rank, comm_sz, n = 1024, local_n;
    double a = 0.0, b = 3.0, h, local_a, local_b, local_int, total_int;
    int source;
    
    MPI_Init(NULL, NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    
    h = (b - a) / n;
    local n = n / comm_sz;
    local a = a + my_rank * local_n * h;
    local b = local a + local n * h;
    local_int = Trap(local_a, local_b, local_n, h);
    
    # sol1
    if (my_rank != 0) {
        MPI_Send(&local_int, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    } else {
        total_int = local_int;
        for (source = 1; source < comm_sz; source++) {
            MPI_Recv(&local_int, 1, MPI_DOUBLE, source, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        	total_int += local_int;  
        }
    }
    
    # sol2
    MPI_Reduce(&local_int, &total_int, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    
    
    if (my_rank == 0) {
        printf("With n = %d trapezoids, our estimate \n", n);
        printf("of the integral from %f to %f = %.15e\n", a, b, total_int);
    }
    MPI_Finalize();
}

double Trap(double left_endpt,double right_endpt,int trap_count,double base_len)
{
    double estimate, x;
    int i;
    estimate = (func(left_endpt) + func(right_endpt)) / 2.0;
    for(i = 1;i < trap_count -1 ;i++){
	x = left_endpt + i *base_len;
	estimate += func(x);
    }
    estimate = estimate * base_len;
    return estimate;	
}

```

MPI_Reduce

– 集合通信中，通信域内的所有进程都参与通信

– 集合通信函数不使用标签，只通过通信域和调用的顺序来进行匹配



```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
double f(double x);
double Local_trap(double a, double b, int n);

int main(int argc, char* argv[]) {
    double global_result = 0.0;
    double a, b;
    int n;
    int thread_count;
    double start, finish;
    thread_count = strol(argv[1], NULL, 10);
    printf("The number of threads is %d\n",thread_count);
	printf("Enter a, b, and n\n");
    scanf("%lf %lf %d", &a, &b, &n);
    start = omp_get_wtime();
    #pragma omp parallel num_threads(thread_count)
    {
        double my_result = 0.0;
        my_result += Local_trap(a, b, n);
        #pragma omp critical
        global_result += my_result;
    }
    finish = omp_get_wtime();
    printf("With n = %d trapezoids, our estimate\n", n);
   	printf("of the integral from %f to %f = %.14e\n", a, b, global_result);
   	printf("Time used in parallel block = %e seconds\n", finish-start);
   	return 0;
}

double Local_trap(double a, double b, int n) {
   double  h, x, my_result;
   double  local_a, local_b;
   int  i, local_n;
   int my_rank = omp_get_thread_num();
   int thread_count = omp_get_num_threads();

   h = (b-a)/n;
   local_n = n/thread_count;
   local_a = a + my_rank*local_n*h;
   local_b = local_a + local_n*h;
   my_result = (f(local_a) + f(local_b))/2.0;
   for (i = 1; i <= local_n-1; i++) {
     x = local_a + i*h;
     my_result += f(x);
   }
   my_result = my_result*h;
   return my_result;
}  /* Local_trap */

```

```c
# pragma omp parallel num_threads(thread_count) \
	reduction(+: global_result)
 {
 	global_result += Local_trap(a, b, n);
 }
```

```c
   global_result = Trap(a, b, n, thread_count);
```

```c
double Trap(double a, double b, int n, int thread_count) {
	double h, approx;
    int i;
    double start, finish;
    h = (b - a) / n;
    approx = (f(a) + f(b)) / 2.0;
    start = omp_get_wtime();
    # pragma omp parallel for num_threads(thread_count) reduction(+: approx) schedule(runtime)
    for (i = 1; i < n; i++) {
        approx += f(a + i * h);
    }
    finish = omp_get_wtime();
    printf("Time used in parallel block = %.14e seconds\n", finish-start);
    approx = h * approx;
   	return approx;


}
```

## 排序

```c
void odd_even_sort(int a[], int n) {
	int phase, i, temp;
    for (phase = 0; phase < n; phase++) {
        if (phase % 2 == 0) {
            for (i = 1; i < n; i += 2) {
                if (a[i - 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i - 1];
                    a[i - 1] = temp;
                } 
            }
        } else {
            for (i = 1; i < n - 1; i += 2) {
                if (a[i + 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i + 1];
                    a[i + 1] = temp;
                }
            }
        }
    }
}
```

```c
void odd_even_sort(int a[], int n) {
	int phase, i, temp;
    for (phase = 0; phase < n; phase++) {
        if (phase % 2 == 0) {
        	# pragma omp parallel for
            for (i = 1; i < n; i += 2) {
                if (a[i - 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i - 1];
                    a[i - 1] = temp;
                } 
            }
        } else {
        	# pragma omp parallel for
            for (i = 1; i < n - 1; i += 2) {
                if (a[i + 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i + 1];
                    a[i + 1] = temp;
                }
            }
        }
    }
}
```

fork-join 2次

```c
void odd_even_sort(int a[], int n) {
	int phase, i, temp;
	#pragma omp parallel
    for (phase = 0; phase < n; phase++) {
        if (phase % 2 == 0) {
            #pragma omp for
            for (i = 1; i < n; i += 2) {
                if (a[i - 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i - 1];
                    a[i - 1] = temp;
                } 
            }
        } else {
            #pragma omp for
            for (i = 1; i < n - 1; i += 2) {
                if (a[i + 1] > a[i]) {
                    temp = a[i];
                    a[i] = a[i + 1];
                    a[i + 1] = temp;
                }
            }
        }
    }
}
```

fork-join 1次

```pseudocode
sort local keys;
for (phase = 0; phase < comm_sz; phase++) {
	partner = compute_partner(phase, my_rank);
    if (I'm not idle) {
        send my keys to partner;
        receive keys from partner;
        if (my_rank < partner) 
        	keep smaller keys;
        else 
        	keep larger keys;
        } 
}
```

```pseudocode
# compute_partner
if (phase % 2 == 0) 
	if (my_rank % 2 != 0) 
		partner = my_rank - 1;
	else 
		partner = my_rank + 1;
else 
	if (my_rank % 2 != 0) 
		partner = my_rank + 1;
	else 
		partner = my_rank - 1;
if (partner = -1 || partner == comm_sz)
	partner = MPI_PROC_NULL;
```

MPI_PROC_NULL是由MPI 库定义的一个常量。在点对点通信中，将它作为源进程或者目标进程的进程号时，调用通信函数后会直接返回，不会产生任何通信。

```c
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

void odd_even_sort(int local_keys[], int local_n, int my_rank, int comm_sz, MPI_Comm comm);
int compute_partner(int phase, int my_rank, int comm_sz);
int compare(const void *a, const void *b);

int main(void) {
    int my_rank, comm_sz;
    int n = 12; // 例如，总共有12个元素
    int local_n; // 每个进程中元素的数量
    int *local_keys;
    int *keys = NULL;
    
    MPI_Init(NULL, NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    local_n = n / comm_sz;
    local_keys = malloc(local_n * sizeof(int));

    if (my_rank == 0) {
        keys = malloc(n * sizeof(int));
        // 初始化keys数组
        for (int i = 0; i < n; i++) {
            keys[i] = rand() % 100; // 生成随机数
        }
        printf("Unsorted keys: ");
        for (int i = 0; i < n; i++) {
            printf("%d ", keys[i]);
        }
        printf("\n");
    }

    MPI_Scatter(keys, local_n, MPI_INT, local_keys, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // 本地排序
    qsort(local_keys, local_n, sizeof(int), compare);

    // 奇偶排序
    odd_even_sort(local_keys, local_n, my_rank, comm_sz, MPI_COMM_WORLD);

    MPI_Gather(local_keys, local_n, MPI_INT, keys, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        printf("Sorted keys: ");
        for (int i = 0; i < n; i++) {
            printf("%d ", keys[i]);
        }
        printf("\n");
        free(keys);
    }

    free(local_keys);
    MPI_Finalize();
    return 0;
}

void odd_even_sort(int local_keys[], int local_n, int my_rank, int comm_sz, MPI_Comm comm) {
    int phase, partner;
    int *recv_keys = malloc(local_n * sizeof(int));
    int *temp_keys = malloc(2 * local_n * sizeof(int));

    for (phase = 0; phase < comm_sz; phase++) {
        partner = compute_partner(phase, my_rank, comm_sz);
        if (partner != MPI_PROC_NULL) {
            MPI_Sendrecv(local_keys, local_n, MPI_INT, partner, 0,
                         recv_keys, local_n, MPI_INT, partner, 0,
                         comm, MPI_STATUS_IGNORE);

            if (my_rank < partner) {
                // 合并并保留较小的键
                int i = 0, j = 0, k = 0;
                while (i < local_n && j < local_n) {
                    if (local_keys[i] <= recv_keys[j]) {
                        temp_keys[k++] = local_keys[i++];
                    } else {
                        temp_keys[k++] = recv_keys[j++];
                    }
                }
                while (i < local_n) {
                    temp_keys[k++] = local_keys[i++];
                }
                while (j < local_n) {
                    temp_keys[k++] = recv_keys[j++];
                }
                for (i = 0; i < local_n; i++) {
                    local_keys[i] = temp_keys[i];
                }
            } else {
                // 合并并保留较大的键
                int i = local_n - 1, j = local_n - 1, k = 2 * local_n - 1;
                while (i >= 0 && j >= 0) {
                    if (local_keys[i] >= recv_keys[j]) {
                        temp_keys[k--] = local_keys[i--];
                    } else {
                        temp_keys[k--] = recv_keys[j--];
                    }
                }
                while (i >= 0) {
                    temp_keys[k--] = local_keys[i--];
                }
                while (j >= 0) {
                    temp_keys[k--] = recv_keys[j--];
                }
                for (i = 0; i < local_n; i++) {
                    local_keys[i] = temp_keys[local_n + i];
                }
            }
        }
    }

    free(recv_keys);
    free(temp_keys);
}

int compute_partner(int phase, int my_rank, int comm_sz) {
    int partner;
    if (phase % 2 == 0) {
        if (my_rank % 2 != 0) {
            partner = my_rank - 1;
        } else {
            partner = my_rank + 1;
        }
    } else {
        if (my_rank % 2 != 0) {
            partner = my_rank + 1;
        } else {
            partner = my_rank - 1;
        }
    }
    if (partner == -1 || partner == comm_sz) {
        partner = MPI_PROC_NULL;
    }
    return partner;
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

```

## 生产者和消费者

```c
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
struct Node* Dequeue(struct Node** queue_head, struct Node** queue_tail);
void Tokenize(char* data, int my_rank, FILE* output_file);

int main(int argc, char* argv[]) {
    int prod_count, cons_count;
    FILE* files[MAX_FILES];
    FILE* output_file;
    int file_count;

    if (argc != 3) {
        Usage(argv[0]);
        return 1;
    }

    prod_count = strtol(argv[1], NULL, 10);
    cons_count = strtol(argv[2], NULL, 10);

    Get_files(files, &file_count);

    output_file = fopen("files/consumer.txt", "w");
    if (output_file == NULL) {
        fprintf(stderr, "Can't open output files/consumer.txt\n");
        return 1;
    }

    Prod_cons(prod_count, cons_count, files, file_count, output_file);

    fclose(output_file);
    return 0;
}

void Usage(char* prog_name) {
    fprintf(stderr, "usage: %s <producer count> <consumer count>\n", prog_name);
    exit(0);
}

void Get_files(FILE* files[], int* file_count_p) {
    int i = 0;
    char filename[MAX_CHAR];
    char filepath[MAX_CHAR + 10];
   
    while (scanf("%s", filename) != -1) {
        snprintf(filepath, sizeof(filepath), "files/%s", filename);
        files[i] = fopen(filepath, "r");
        if (files[i] == NULL) {
            fprintf(stderr, "Can't open %s\n", filepath);
            fprintf(stderr, "Quitting . . . \n");
            exit(-1);
        }
        i++;
    }
    *file_count_p = i;
}

void Prod_cons(int prod_count, int cons_count, FILE* files[], int file_count, FILE* output_file) {
    int thread_count = prod_count + cons_count;
    struct Node* queue_head = NULL;
    struct Node* queue_tail = NULL;
    int prod_done_count = 0;

#   pragma omp parallel num_threads(thread_count) default(none) \
    shared(queue_head, queue_tail, files, prod_count, cons_count, \
           prod_done_count, file_count, output_file)
    {
        int my_rank = omp_get_thread_num();
        if (my_rank < prod_count) {
            for (int f = my_rank; f < file_count; f += prod_count) {
                Read_file(files[f], &queue_head, &queue_tail, my_rank);
            }
#           pragma omp atomic
            prod_done_count++;
        } else {
            struct Node* tmp_node;
            while (prod_done_count < prod_count || queue_head != NULL) {
                tmp_node = Dequeue(&queue_head, &queue_tail);
                if (tmp_node != NULL) {
                    Tokenize(tmp_node->data, my_rank, output_file);
                    free(tmp_node->data);
                    free(tmp_node);
                }
            }
        }
    }
}

void Read_file(FILE* file, struct Node** queue_head, struct Node** queue_tail, int my_rank) {
    char* line = malloc(MAX_CHAR * sizeof(char));
    if (line == NULL) {
        fprintf(stderr, "Thread %d > malloc failed\n", my_rank);
        exit(-1);
    }
    while (fgets(line, MAX_CHAR, file) != NULL) {
        Enqueue(line, queue_head, queue_tail);
        line = malloc(MAX_CHAR * sizeof(char));
        if (line == NULL) {
            fprintf(stderr, "Thread %d > malloc failed\n", my_rank);
            exit(-1);
        }
    }
    free(line);
    fclose(file);
}

void Enqueue(char* line, struct Node** queue_head, struct Node** queue_tail) {
    struct Node* tmp_node = malloc(sizeof(struct Node));
    if (tmp_node == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(-1);
    }
    tmp_node->data = line;
    tmp_node->next = NULL;

#   pragma omp critical
    {
        if (*queue_tail == NULL) {
            *queue_head = tmp_node;
            *queue_tail = tmp_node;
        } else {
            (*queue_tail)->next = tmp_node;
            *queue_tail = tmp_node;
        }
    }
}

struct Node* Dequeue(struct Node** queue_head, struct Node** queue_tail) {
    struct Node* tmp_node = NULL;
    if (*queue_head == NULL)
        return NULL;

#   pragma omp critical
    {
        if (*queue_head != NULL) {
            tmp_node = *queue_head;
            *queue_head = (*queue_head)->next;
            if (*queue_head == NULL) {
                *queue_tail = NULL;
            }
        }
    }
    return tmp_node;
}

void Tokenize(char* data, int my_rank, FILE* output_file) {
    char* my_token;
    char* saveptr;
    my_token = strtok_r(data, " \t\n", &saveptr);
    while (my_token != NULL) {
#       pragma omp critical
        {
            fprintf(output_file, "Thread %d token: %s\n", my_rank, my_token);
        }
        my_token = strtok_r(NULL, " \t\n", &saveptr);
    }
}

```

## 蒙特卡洛

```c
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<time.h>
#define TOTAL_NUM 10000000                          //设置点的总数
#define THREAD_NUM 2                                //线程总数

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;   //定义互斥锁
int circle_num = 0;                                 //统计圆内点数
int num = 0;										//计数用，防止程序出错

void* monte_carlo(void* tid)                        //统计函数，每个子线程算200遍
{
    srand((unsigned)time(NULL));
    int i = 0;
    while(i<TOTAL_NUM/THREAD_NUM)
    {
        pthread_mutex_lock(&lock);                  //申请互斥锁
        
        /*产生随机的x、y坐标值*/
        double pointX = (double)rand()/(double)RAND_MAX;
        double pointY = (double)rand()/(double)RAND_MAX;
        double l = pointX*pointX+pointY*pointY;

        /*判断是否位于圆内*/
        if(l<=1.0)
            ++circle_num;
        ++num;
        ++i;
        
        pthread_mutex_unlock(&lock);                //释放互斥锁
        
    }

}

int main()
{
    pthread_t thread[THREAD_NUM];                   //线程定义
    int i, state;

    for(i = 0;i<THREAD_NUM;i++)                     //线程创建
    {
        printf("create thread%d\n", i);
        state = pthread_create(&thread[i], NULL, monte_carlo, NULL);
        if(state)
        {
            printf("error!\n");
            exit(-1);
        }
    }

    for(i = 0;i<THREAD_NUM;i++)                     //等待子线程完成
    {
        pthread_join(thread[i],NULL);
    }

    pthread_mutex_destroy(&lock);                   //销毁互斥锁

    /*将pi的结果打印*/
    printf("num = %d, circle_num = %d, pi = %.5lf\n", num, circle_num, 4.0*circle_num/TOTAL_NUM);

    return 0;
}

```

```c
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<mpi.h>
 
long long int get_num(long long int n)
{
    double x,y,d;   //模拟生成的点(x,y)，以及该点到原点的距离d
    long long int num = 0, i;   //落入四分之一圆的点数
    srand(time(NULL));   //随机种子
    for(i=0; i<n; i++){
        x=(double)rand()/(double)RAND_MAX;
        y=(double)rand()/(double)RAND_MAX;
        d=x*x+y*y;
        if(d<=1)
            num += 1;
    }
    return num;
}
 
int main(int argc,char** argv){
    long long int n;
    int size,rank;
    MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Status status;
    MPI_Init(&argc,&argv); //初始化
    MPI_Comm_size(comm,&size);  //进程总数
    MPI_Comm_rank(comm,&rank);  //当前进程标识
    sscanf(argv[1],"%lld",&n);  //通过参数获取一共模拟多少个点
 
    clock_t startTime, endTime;   //并行时间
    startTime=clock();
    MPI_Bcast(&n,1,MPI_LONG_LONG,0,comm);   //将总数广播到每个进程
    
    long long int Num, num;   //所有进程的落入四分之一圆区域的总点数与每个进程的落入四分之一圆区域的总点数
    num = get_num(n/size);  //计算每个进程能均分的点数
    MPI_Barrier(comm);
    MPI_Reduce(&num,&Num,1,MPI_LONG_LONG,MPI_SUM,0,comm);   //将每个进程计算的结果求和
    if(rank==0){
        if(num%size != 0)   //根进程计算不能整除的点数
            Num += get_num(n%size);
        double pi=(double)Num/(double)n*4;   //根据开头分析的公式计算圆周率
        endTime=clock();
        printf("pi=%lf\n",pi);
        printf("并行计算时间time=%dms\n",int(endTime-startTime));  //输出并行时间
    }
    
    MPI_Finalize();
    return 0;
}
```

```c
#include <omp.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>
 
int main(int argc,char** argv){
    long long int n, num = 0, i;
    double x,y,d;
    int num_thread = atoi(argv[2]);
    
    sscanf(argv[1],"%lld",&n);
    
    clock_t startTime, endTime;
    startTime=clock();
    
    srand(time(NULL));
    omp_set_num_threads(num_thread);
    #pragma omp parallel shared(n) private(i,x,y,d) reduction(+:num)
    {
        #pragma omp for schedule(guided)
        for(i=0; i<n; i++) {     
            x=(double)rand()/(double)RAND_MAX;
            y=(double)rand()/(double)RAND_MAX;
            d=x*x+y*y;
            if(d<=1)
                num += 1;
        }
    }
    double pi=(double)num/(double)n*4;
    endTime=clock();
    printf("pi=%lf\n",pi);
    printf("并行计算时间time=%dms\n",int(endTime-startTime));
    
    return 0;
}
```

## pi的计算

```c
#include <stdio.h>
#include <omp.h>

#define N 100000

int main() {
    double pi = 0.0, w;
    long i;

    w = 1.0 / N;

    #pragma omp parallel shared(pi, w) private(i)
    {
        double local_sum = 0.0;

        #pragma omp for
        for (i = 0; i < N; i++) {
            double x = (i + 0.5) * w;
            local_sum += 4.0 / (1.0 + x * x);
        }

        #pragma omp critical
        {
            pi += local_sum;
        }
    }

    pi *= w;
    printf("pi is %f\n", pi);

    return 0;
}

```

```c
#include <stdio.h>
#include <mpi.h>

#define N 100000

int main(int argc, char *argv[]) {
    double local = 0.0, pi = 0.0, w, temp;
    long i, taskid, numtasks;

    w = 1.0 / N;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &taskid);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);

    for (i = taskid; i < N; i += numtasks) {
        temp = (i + 0.5) * w;
        local += 4.0 / (1.0 + temp * temp);
    }

    MPI_Reduce(&local, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (taskid == 0) {
        pi *= w;
        printf("pi is %f\n", pi);
    }

    MPI_Finalize();
    return 0;
}

```

```c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long long n = 100000000; // 设置全局变量 n
int thread_count;
double sum = 0.0;
pthread_mutex_t mutex;

void* Thread_sum(void* rank);

int main(int argc, char* argv[]) {
    long thread;
    pthread_t* thread_handles;

    thread_count = strtol(argv[1], NULL, 10); // 获取线程数
    thread_handles = malloc(thread_count * sizeof(pthread_t));
    pthread_mutex_init(&mutex, NULL);

    for (thread = 0; thread < thread_count; thread++) {
        pthread_create(&thread_handles[thread], NULL, Thread_sum, (void*) thread);
    }

    for (thread = 0; thread < thread_count; thread++) {
        pthread_join(thread_handles[thread], NULL);
    }

    printf("With n = %lld terms,\n", n);
    printf("   Our estimate of pi = %.15f\n", 4.0 * sum);

    pthread_mutex_destroy(&mutex);
    free(thread_handles);
    return 0;
}

void* Thread_sum(void* rank) {
    long my_rank = (long) rank;
    double factor;
    long long i;
    long long my_n = n / thread_count;
    long long my_first_i = my_n * my_rank;
    long long my_last_i = my_first_i + my_n;
    double local_sum = 0.0;

    if (my_first_i % 2 == 0) // even
        factor = 1.0;
    else // odd
        factor = -1.0;

    for (i = my_first_i; i < my_last_i; i++, factor = -factor) {
        local_sum += factor / (2 * i + 1);
    }

    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

```

