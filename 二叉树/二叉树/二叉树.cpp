#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

void CreateBiTree(BiTree* T)
{
    char ch;
    scanf_s(" %c", &ch);   

    if (ch == '#') {
        *T = NULL;     
    }
    else {
        *T = (BiTree)malloc(sizeof(BiTNode)); 
        (*T)->data = ch;                      
        CreateBiTree(&((*T)->lchild));        
        CreateBiTree(&((*T)->rchild));       
    }
}

void PreOrder(BiTree T)
{
    if (T != NULL) {
        printf("%c ", T->data);
        PreOrder(T->lchild);
        PreOrder(T->rchild);
    }
}
void InOrder(BiTree T)
{
    if (T) {
        InOrder(T->lchild);
        printf("%c ", T->data);
        InOrder(T->rchild);
    }
}

void PostOrder(BiTree T)
{
    if (T) {
        PostOrder(T->lchild);
        PostOrder(T->rchild);
        printf("%c ", T->data);
    }
}

int main()
{
    BiTree T;
    printf("请按先序输入二叉树，#代表空结点：\n");
    CreateBiTree(&T);
    printf("先序遍历结果：");
    PreOrder(T);
    printf("\n中序遍历结果：");
    InOrder(T);
    printf("\n后序遍历结果：");
    PostOrder(T);
    return 0;
}
