#include <stdio.h>
#include <stdlib.h>

typedef int Datatype;
struct Node   
{
    Datatype data;
    struct Node* next;
};

struct LinkQueue 
{
    struct Node* front;  
    struct Node* rear;   
};
typedef struct Node Node;
typedef struct LinkQueue LinkQueue;


LinkQueue* InitQueue()
{
    LinkQueue* q = (LinkQueue*)malloc(sizeof(LinkQueue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

int IsEmpty(LinkQueue* q)
{
    return q->front == NULL;
}

int EnQueue(LinkQueue* q, Datatype x)
{
 
    Node* newnode = (Node*)malloc(sizeof(Node));
    if (newnode == NULL)
    {
        printf("内存分配失败\n");
        return 0;
    }
    newnode->data = x;
    newnode->next = NULL;

    if (IsEmpty(q))
    {
       
        q->front = newnode;
        q->rear = newnode;
    }
    else
    {
       
        q->rear->next = newnode;
        q->rear = newnode;
    }
    return 1;
}

int DeQueue(LinkQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        printf("队列为空，不能出队！\n");
        return 0;
    }
    Node* p = q->front;   
    *x = p->data;
    q->front = q->front->next; 

    if (q->front == NULL)
    {
        q->rear = NULL;
    }
    free(p);
    return 1;
}

int GetFront(LinkQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        printf("队列为空，没有队首元素！\n");
        return 0;
    }
    *x = q->front->data;
    return 1;
}

void FreeQueue(LinkQueue* q)
{
    Datatype temp;
    while (!IsEmpty(q))
    {
        DeQueue(q, &temp);
    }
    free(q);
}

int main()
{
    LinkQueue* q = InitQueue();
    Datatype val;

    EnQueue(q, 23);
    EnQueue(q, 71);
    EnQueue(q, 56);

    GetFront(q, &val);
    printf("队首元素：%d\n", val);

    DeQueue(q, &val);
    printf("出队元素：%d\n", val);

    GetFront(q, &val);
    printf("新队首：%d\n", val);

    if (IsEmpty(q))
        printf("队列空\n");
    else
        printf("队列非空\n");

    FreeQueue(q);
    return 0;
}

