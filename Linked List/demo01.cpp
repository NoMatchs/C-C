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

void DeleteDuplicates(ListNode *head, int n)
{
    int *flag = (int *)malloc(sizeof(int) * (n + 1));

    for (int i = 0; i <= n; i++)
    {
        flag[i] = 0;
    }

    ListNode *prev = head;
    ListNode *p = head->next;

    while (p != NULL)
    {
        int m = (p->data > 0) ? p->data : -p->data;

        if (flag[m] == 0)
        {
            flag[m] = 1;
            prev = p;
            p = p->next;
        }
        else
        {
            prev->next = p->next;
            free(p);
            p = prev->next;
        }
    }
    free(flag);
}

void rearrange(ListNode *head)
{
    if (head->next == NULL || head->next->next == NULL)
    {
        return;
    }

    ListNode *oddHead = (ListNode *)malloc(sizeof(ListNode));
    ListNode *evenHead = (ListNode *)malloc(sizeof(ListNode));

    oddHead->next = NULL;
    evenHead->next = NULL;

    ListNode *p = head->next;
    ListNode *oddtail = oddHead;

    int idx = 1;

    while (p != NULL)
    {
        ListNode *next = p->next;
        if (idx % 2 == 1)
        {
            oddtail->next = p;
            oddtail = p;
            p->next = NULL;
        }
        else
        {
            p->next = evenHead->next;
            evenHead->next = p;
        }
        p = next;
        idx++;
    }

    oddtail->next = evenHead->next;

    head->next = oddHead->next;

    free(oddHead);
    free(evenHead);
}

int main()
{
    int a[] = {1, 2, 3, 4, 5, 6};

    cout << sizeof(a) / sizeof(int) << endl;

    LinkList L = createTail(a, sizeof(a) / sizeof(int));
    PrintList(L);

    DeleteDuplicates(L, sizeof(a) / sizeof(int));
    PrintList(L);

    rearrange(L);
    PrintList(L);

    // // InsertNode(L, 2, 99);
    // // PrintList(L);

    // // int Value;
    // // DeleteNode(L, 2, &Value);
    // // cout << "Deleted: " << Value << endl;
    // // PrintList(L);

    // cout << "Head Insert:" << endl;

    // Head_Insert(L, 99);
    // PrintList(L);

    // cout << "Tail Insert:" << endl;

    // Tail_Insert(L, 4);
    // PrintList(L);

    return 0;
}