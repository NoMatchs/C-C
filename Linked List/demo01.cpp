// #include <iostream>
// using namespace std;

// struct ListNode
// {
//     int val;
//     ListNode *next;
//     ListNode() : val(0), next(nullptr) {}
//     ListNode(int x) : val(x), next(nullptr) {}
//     ListNode(int x, ListNode *next) : val(x), next(next) {}
// };

// void traverse(ListNode *head)
// {
//     for (ListNode *current = head; current != nullptr; current = current->next)
//     {
//         cout << current->val << " ";
//     }
// }

// ListNode *insertHead(ListNode *head, int val)
// {
//     return new ListNode(val, head);
// }

// int main()
// {

//     return 0;
// }

#include <iostream>
using namespace std;

typedef int ElemType;

typedef struct ListNode // Have a Head node
{
    ElemType data;
    struct ListNode *next;
} ListNode, *LinkList;

void Add_Node_C(ElemType element)
{
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    node->data = element;
    node->next = NULL;
}

void Add_Node_CPP(ElemType element)
{
    ListNode *n = new ListNode;
    n->data = element;
    n->next = NULL;
}

LinkList createTail(int a[], int n)
{
    LinkList Head = (ListNode *)malloc(sizeof(ListNode));
    Head->next = NULL;

    ListNode *Tail = Head;

    for (int i = 0; i < n; i++)
    {
        ListNode *node = (ListNode *)malloc(sizeof(ListNode));
        node->data = a[i];
        node->next = NULL;
        Tail->next = node;
        Tail = node;
    }
    return Head;
}

void PrintList(LinkList L)
{
    ListNode *Head = L->next;
    while (Head != NULL)
    {
        cout << Head->data << " ";
        Head = Head->next;
    }
    cout << endl;
}

ListNode *GetElement_Position(LinkList L, int Position)
{
    if (Position < 0)
    {
        return NULL;
    }
    ListNode *Target = L;
    int posi = 0;
    while (Target != NULL && posi < Position)
    {
        Target = Target->next;
        posi++;
    }
    return Target;
}

ListNode *GetElement_Value(LinkList L, int Value)
{
    ListNode *Target = L->next;
    while (Target != NULL && Target->data != Value)
    {
        Target = Target->next;
    }
    return Target;
}

int InsertNode(LinkList L, int Position, int Value)
{
    if (Position < 1)
    {
        return 0;
    }
    ListNode *Target = GetElement_Position(L, Position - 1);
    if (Target == NULL)
    {
        return 0;
    }
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    node->data = Value;
    node->next = Target->next;
    Target->next = node;
    return 1;
}

int DeleteNode(LinkList L, int Position, int *Value)
{
    if (Position < 1)
    {
        return 0;
    }
    ListNode *Target = GetElement_Position(L, Position - 1);
    if (Target == NULL || Target->next == NULL)
    {
        return 0;
    }
    ListNode *De_Node = Target->next;
    Target->next = De_Node->next;
    *Value = De_Node->data;
    free(De_Node);
    return 1;
}

void Head_Insert(ListNode *L, ElemType Value)
{
    ListNode *Node = (ListNode *)malloc(sizeof(ListNode));
    Node->data = Value;
    Node->next = L->next;
    L->next = Node;
}

void Tail_Insert(ListNode *L, ElemType Value)
{
    ListNode *Node = (ListNode *)malloc(sizeof(ListNode));
    ListNode *Head = L;
    while (Head->next != NULL)
    {
        Head = Head->next;
    }
    Node->data = Value;
    Node->next = NULL;
    Head->next = Node;
}

int main()
{
    int a[] = {1, 2, 3};
    LinkList L = createTail(a, 3);
    PrintList(L);

    // InsertNode(L, 2, 99);
    // PrintList(L);

    // int Value;
    // DeleteNode(L, 2, &Value);
    // cout << "Deleted: " << Value << endl;
    // PrintList(L);

    cout << "Head Insert:" << endl;

    Head_Insert(L, 99);
    PrintList(L);

    cout << "Tail Insert:" << endl;

    Tail_Insert(L, 4);
    PrintList(L);

    return 0;
}