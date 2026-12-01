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

typedef struct ListNode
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

int main()
{
    int a[] = {1, 2, 3};
    LinkList L = createTail(a, 3);
    PrintList(L);
    return 0;
}