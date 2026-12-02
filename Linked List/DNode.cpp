#include <iostream>

using namespace std;

typedef int ElemType;

typedef struct DNode
{
    ElemType data;
    struct DNode *prior;
    struct DNode *next;
} DNode;

DNode *Create_DList(int a[], int n)
{
    DNode *L = (DNode *)malloc(sizeof(DNode));

    L->prior = NULL;
    L->next = NULL;

    DNode *Tail = L;

    for (int i = 0; i < n; i++)
    {
        DNode *node = (DNode *)malloc(sizeof(DNode));
        node->data = a[i];
        node->prior = Tail;
        node->next = NULL;
        Tail->next = node;
        Tail = node;
    }

    return L;
}

void Insert(DNode *p, ElemType e)
{
    DNode *node = (DNode *)malloc(sizeof(DNode));
    node->data = e;

    DNode *q = p->next;

    node->prior = p;
    node->next = q;
    if (q != NULL)
    {
        q->prior = node;
    }
    p->next = node;
}

void Delete(DNode *p)
{
    DNode *q = p->next;
    if (q == NULL)
    {
        return;
    }
    DNode *r = q->next;
    p->next = r;
    if (r != NULL)
    {
        r->prior = p;
    }
    free(q);
}

void ForwardPrint(DNode *L)
{
    DNode *p = L->next;
    while (p != NULL)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

void BackWardPrint(DNode *L)
{
    DNode *p = L;
    while (p->next != NULL)
    {
        p = p->next;
    }
    for (; p != L; p = p->prior)
    {
        cout << p->data << " ";
    }
    cout << endl;
}

// void DeleteDuplicates(DNode)

int main()
{
    int a[] = {1, 2, 3};
    DNode *L = Create_DList(a, 3);

    printf("正向: ");
    ForwardPrint(L); // 1 2 3

    DNode *first = L->next; // 指向首元结点 1
    Insert(first, 99);      // 1 后面插 99
    printf("插入后正向: ");
    ForwardPrint(L); // 1 99 2 3
    printf("插入后反向: ");
    BackWardPrint(L); // 3 2 99 1

    Delete(first); // 删 1 的后继（99）
    printf("删除后正向: ");
    ForwardPrint(L); // 1 2 3
    printf("删除后反向: ");
    BackWardPrint(L); // 3 2 1
    return 0;
}