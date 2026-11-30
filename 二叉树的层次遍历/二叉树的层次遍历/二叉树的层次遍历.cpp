#include<stdio.h>
#include<stdlib.h>
typedef struct BiTNode
{
	char data;
	struct BiTNode* lchild, * rchild;
}BiTNode, * BiTree;

typedef struct QNode {
	BiTree data;
	struct QNode* next;
} QNode, * QueuePtr;
typedef struct {
    QueuePtr front, rear;
} LinkQueue;

/* 1. 按先序序列创建二叉树，# 表示空树 */
BiTree CreateBiTree(void) {
    char ch;
    scanf_s(" %c", &ch);   // 前面的空格用于跳过换行和空白字符

    if (ch == '#') {
        return NULL;
    }

    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    if (!T) {
        exit(EXIT_FAILURE);
    }

    T->data = ch;
    T->lchild = CreateBiTree();
    T->rchild = CreateBiTree();

    return T;
}

/* 初始化队列 */
void InitQueue(LinkQueue* Q) {
    Q->front = Q->rear = (QueuePtr)malloc(sizeof(QNode));
    if (!Q->front) {
        exit(EXIT_FAILURE);
    }
    Q->front->next = NULL;
}

/* 判断队列是否为空 */
int QueueEmpty(LinkQueue* Q) {
    return Q->front == Q->rear;
}

/* 入队 */
void EnQueue(LinkQueue* Q, BiTree T) {
    QueuePtr p = (QueuePtr)malloc(sizeof(QNode));
    if (!p) {
        exit(EXIT_FAILURE);
    }

    p->data = T;
    p->next = NULL;
    Q->rear->next = p;
    Q->rear = p;
}

/* 出队 */
BiTree DeQueue(LinkQueue* Q) {
    QueuePtr p = Q->front->next;
    BiTree T = p->data;

    Q->front->next = p->next;
    if (Q->rear == p) {
        Q->rear = Q->front;
    }

    free(p);
    return T;
}

/* 2. 利用队列进行层次遍历 */
void LevelOrder(BiTree T) {
    LinkQueue Q;
    InitQueue(&Q);

    if (T) {
        EnQueue(&Q, T);
    }

    while (!QueueEmpty(&Q)) {
        BiTree p = DeQueue(&Q);

        printf("%c ", p->data);

        if (p->lchild) {
            EnQueue(&Q, p->lchild);
        }
        if (p->rchild) {
            EnQueue(&Q, p->rchild);
        }
    }

    free(Q.front);
}

/* 3. 统计二叉树结点总数 */
int CountNodes(BiTree T) {
    if (!T) {
        return 0;
    }

    return CountNodes(T->lchild) + CountNodes(T->rchild) + 1;
}

/* 4. 统计叶子结点总数 */
int CountLeaves(BiTree T) {
    if (!T) {
        return 0;
    }

    if (!T->lchild && !T->rchild) {
        return 1;
    }

    return CountLeaves(T->lchild) + CountLeaves(T->rchild);
}

/* 5. 计算二叉树深度：空树深度为 0，根结点深度为 1 */
int TreeDepth(BiTree T) {
    if (!T) {
        return 0;
    }

    int leftDepth = TreeDepth(T->lchild);
    int rightDepth = TreeDepth(T->rchild);

    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}

/* 释放二叉树 */
void DestroyTree(BiTree T) {
    if (!T) {
        return;
    }

    DestroyTree(T->lchild);
    DestroyTree(T->rchild);
    free(T);
}

int main(void) {
    BiTree T;

    printf("请输入先序序列（#表示空，例如 ABC##D##EF###）：");
    T = CreateBiTree();

    printf("层次遍历结果：");
    LevelOrder(T);
    printf("\n");

    printf("结点总数：%d\n", CountNodes(T));
    printf("叶子结点总数：%d\n", CountLeaves(T));
    printf("二叉树深度：%d\n", TreeDepth(T));

    DestroyTree(T);

    return 0;
}
	