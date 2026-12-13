#include <stdio.h>
#include <stdlib.h>

#define MAXINT 32767
#define MAXVERNUM 20

typedef char VertexType;
typedef int ArcType;

int visited[MAXVERNUM];

typedef struct {
    VertexType vertexs[MAXVERNUM];
    ArcType arcs[MAXVERNUM][MAXVERNUM];
    int vertexnum, arcnum;
} AMUndirGraph;

int LocateVertex(AMUndirGraph *graph, VertexType vertex) {
    int i;
    for (i = 0; i < graph->vertexnum; i++) {
        if (graph->vertexs[i] == vertex) {
            return i;
        }
    }
    return -1;
}

AMUndirGraph *CreateDefaultGraph() {
    AMUndirGraph *graph = (AMUndirGraph *)malloc(sizeof(AMUndirGraph));
    VertexType vs[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    int edges[8][3] = {{0,1,20},{0,4,51},{1,2,85},{1,3,21},{2,3,66},{2,5,37},{3,4,26},{4,5,43}};
    int i, j, k, x, y;
    graph->vertexnum = 6;
    graph->arcnum = 8;
    for (i = 0; i < graph->vertexnum; i++) {
        graph->vertexs[i] = vs[i];
    }
    for (i = 0; i < graph->vertexnum; i++) {
        for (j = 0; j < graph->vertexnum; j++) {
            graph->arcs[i][j] = MAXINT;
        }
    }
    for (k = 0; k < graph->arcnum; k++) {
        x = edges[k][0];
        y = edges[k][1];
        graph->arcs[x][y] = edges[k][2];
        graph->arcs[y][x] = edges[k][2];
    }
    return graph;
}

AMUndirGraph *CreateUndirGraphFromInput() {
    AMUndirGraph *graph = (AMUndirGraph *)malloc(sizeof(AMUndirGraph));
    VertexType v1, v2;
    ArcType weight;
    int i, j, k, x, y;
    printf("请输入顶点数和边数（如：6 8）：");
    scanf("%d %d", &graph->vertexnum, &graph->arcnum);
    printf("请依次输入各顶点（如：A B C D E F）：\n");
    for (i = 0; i < graph->vertexnum; i++) {
        scanf(" %c", &graph->vertexs[i]);
    }
    for (i = 0; i < graph->vertexnum; i++) {
        for (j = 0; j < graph->vertexnum; j++) {
            graph->arcs[i][j] = MAXINT;
        }
    }
    printf("请依次输入每条边的两个顶点和权值（如：A B 20）：\n");
    for (k = 0; k < graph->arcnum; k++) {
        scanf(" %c %c %d", &v1, &v2, &weight);
        x = LocateVertex(graph, v1);
        y = LocateVertex(graph, v2);
        graph->arcs[x][y] = weight;
        graph->arcs[y][x] = weight;
    }
    return graph;
}

void PrintMatrix(AMUndirGraph *graph) {
    int i, j;
    printf("    ");
    for (i = 0; i < graph->vertexnum; i++) {
        printf("  %c", graph->vertexs[i]);
    }
    printf("\n");
    for (i = 0; i < graph->vertexnum; i++) {
        printf("%2c  ", graph->vertexs[i]);
        for (j = 0; j < graph->vertexnum; j++) {
            if (graph->arcs[i][j] == MAXINT) {
                printf("  ∞");
            } else {
                printf("%3d", graph->arcs[i][j]);
            }
        }
        printf("\n");
    }
}

int FirstAdjVertex(AMUndirGraph *graph, int vi) {
    int i;
    for (i = 0; i < graph->vertexnum; i++) {
        if (graph->arcs[vi][i] != MAXINT) {
            return i;
        }
    }
    return -1;
}

int NextAdjVertex(AMUndirGraph *graph, int vi, int vj) {
    int i;
    for (i = vj + 1; i < graph->vertexnum; i++) {
        if (graph->arcs[vi][i] != MAXINT) {
            return i;
        }
    }
    return -1;
}

void DFS(AMUndirGraph *graph, int vertex) {
    int v;
    printf("%c ", graph->vertexs[vertex]);
    visited[vertex] = 1;
    for (v = FirstAdjVertex(graph, vertex); v >= 0; v = NextAdjVertex(graph, vertex, v)) {
        if (!visited[v]) {
            DFS(graph, v);
        }
    }
}

void DFSTraverse(AMUndirGraph *graph) {
    int i;
    for (i = 0; i < graph->vertexnum; i++) {
        visited[i] = 0;
    }
    printf("深度优先遍历(DFS)：");
    for (i = 0; i < graph->vertexnum; i++) {
        if (!visited[i]) {
            DFS(graph, i);
        }
    }
    printf("\n");
}

typedef struct {
    int data[MAXVERNUM];
    int front, rear;
} SeqQueue;

void InitQueue(SeqQueue *q) {
    q->front = 0;
    q->rear = 0;
}

void EnQueue(SeqQueue *q, int x) {
    q->data[q->rear] = x;
    q->rear = (q->rear + 1) % MAXVERNUM;
}

int DeQueue(SeqQueue *q) {
    int x = q->data[q->front];
    q->front = (q->front + 1) % MAXVERNUM;
    return x;
}

int QueueEmpty(SeqQueue *q) {
    return q->front == q->rear;
}

void BFS(AMUndirGraph *graph, int vertex) {
    SeqQueue q;
    int vi, vj;
    printf("%c ", graph->vertexs[vertex]);
    visited[vertex] = 1;
    InitQueue(&q);
    EnQueue(&q, vertex);
    while (!QueueEmpty(&q)) {
        vi = DeQueue(&q);
        for (vj = FirstAdjVertex(graph, vi); vj >= 0; vj = NextAdjVertex(graph, vi, vj)) {
            if (!visited[vj]) {
                printf("%c ", graph->vertexs[vj]);
                visited[vj] = 1;
                EnQueue(&q, vj);
            }
        }
    }
}

void BFSTraverse(AMUndirGraph *graph) {
    int i;
    for (i = 0; i < graph->vertexnum; i++) {
        visited[i] = 0;
    }
    printf("广度优先遍历(BFS)：");
    for (i = 0; i < graph->vertexnum; i++) {
        if (!visited[i]) {
            BFS(graph, i);
        }
    }
    printf("\n");
}

int main() {
    AMUndirGraph *graph;
    int choice;
    system("chcp 65001 > nul");
    printf("实验9 图的创建和遍历\n");
    printf("1. 使用老师示例图（A-F，6顶点8条边）\n");
    printf("2. 手动输入图数据\n");
    printf("请选择（1 或 2）：");
    scanf("%d", &choice);
    if (choice == 2) {
        graph = CreateUndirGraphFromInput();
    } else {
        graph = CreateDefaultGraph();
    }
    printf("\n邻接矩阵：\n");
    PrintMatrix(graph);
    DFSTraverse(graph);
    BFSTraverse(graph);
    free(graph);
    return 0;
}
