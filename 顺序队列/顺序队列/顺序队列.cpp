#include <stdio.h>
#include<stdlib.h>
typedef int Datatype;
struct SeqQueue
{
    int front;
    int rear;
    int maxsize;
    Datatype* elements;
};
typedef struct SeqQueue SeqQueue;
SeqQueue* InitQueue(int size)
{
    SeqQueue* q=(SeqQueue*)malloc(sizeof(SeqQueue));
    q->maxsize = size;
    q->front = 0;
    q->rear = 0;
    q->elements = (Datatype*)malloc(sizeof(Datatype) * size);
    return q;
}
int IsEmpty(SeqQueue* q)
{
    return q->front == q->rear;
}
int IsFull(SeqQueue* q)
{
    return(q->rear + 1) % q->maxsize == q->front;

}
int EnQueue(SeqQueue* q, Datatype x)
{
    if (IsFull(q))
    {
        printf("队列已满，无法入队!\n");
        return 0;
    }
    q->elements[q->rear] = x;
    q->rear = (q->rear + 1) % q->maxsize;
    return 1;
}
int DeQueue(SeqQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        printf("队列为空，无法出队!\n");
        return 0;
    }
    *x = q->elements[q->front];
    q->front = (q->front + 1) % q->maxsize;
    return 1;
}
int GetFront(SeqQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        printf("队列为空，没有队首元素!\n");
        return 0;
    }
    *x = q->elements[q->front];
    return 1;
}
void FreeQueue(SeqQueue* q)
{
    free(q->elements);
    free(q);
}

int main()
{
    SeqQueue* q = InitQueue(5);
    Datatype val;

    EnQueue(q, 10);
    EnQueue(q, 20);
    EnQueue(q, 30);

    GetFront(q, &val);
    printf("队首元素:%d\n", val);

    DeQueue(q, &val);
    printf("出队元素:%d\n", val);

    GetFront(q, &val);
    printf("新的队首：%d\n", val);

    if (IsEmpty(q)) printf("队列空\n");
    else printf("队列非空\n");

    FreeQueue(q);
    return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
