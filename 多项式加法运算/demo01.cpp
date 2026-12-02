#include <iostream>
#include <cstdlib>

using namespace std;

typedef struct PolyNode
{
    int coefficient;
    int exponent;
    struct PolyNode *next;
} PolyNode;

PolyNode *CreateNode(int coef, int exp)
{
    PolyNode *node = (PolyNode *)malloc(sizeof(PolyNode));
    if (!node)
    {
        cout << "Memory Allocation Failure" << endl;
        exit(1);
    }

    node->coefficient = coef;
    node->exponent = exp;
    node->next = NULL;

    return node;
}

void Tail_Insert(PolyNode **poly, int coef, int exp)
{
    if (coef == 0)
    {
        return;
    }

    PolyNode *node = CreateNode(coef, exp);

    if (*poly == NULL || (*poly)->exponent < exp)
    {
        node->next = *poly;
        *poly = node;

        return;
    }

    PolyNode *prev = *poly;
    while (prev->next != NULL && prev->next->exponent > exp)
    {
        prev = prev->next;
    }

    if (prev->next != NULL && prev->next->exponent == exp)
    {
        prev->next->coefficient += coef;
        if (prev->next->coefficient == 0)
        {
            PolyNode *tmp = prev->next;
            prev->next = tmp->next;
            free(tmp);
        }
        free(node);
        return;
    }

    node->next = prev->next;
    prev->next = node;
}

PolyNode *CreatePolynomial()
{
    PolyNode *poly = NULL;
    int coef, exp;
    cout << "Please enter the terms of the polynomial(coefficients and exponents), and exter 0 to end: " << endl;
    while (cin >> coef >> exp)
    {
        if (coef == 0 && exp == 0)
        {
            break;
        }
        Tail_Insert(&poly, coef, exp);
    }
    return poly;
}

PolyNode *AddPolynomial(PolyNode *pa, PolyNode *pb)
{
    PolyNode *result = NULL;
    PolyNode *p = pa, *q = pb;
    while (p != NULL && q != NULL)
    {
        if (p->exponent > q->exponent)
        {
            Tail_Insert(&result, p->coefficient, p->exponent);
            p = p->next;
        }
        else if (p->exponent < q->exponent)
        {
            Tail_Insert(&result, q->coefficient, q->exponent);
            q = q->next;
        }
        else
        {
            int sum = p->coefficient + q->coefficient;
            if (sum != 0)
            {
                Tail_Insert(&result, sum, q->exponent);
            }
            p = p->next;
            q = q->next;
        }
    }

    while (p != NULL)
    {
        Tail_Insert(&result, p->coefficient, p->exponent);
        p = p->next;
    }

    while (q != NULL)
    {
        Tail_Insert(&result, q->coefficient, q->exponent);
        q = q->next;
    }

    return result;
}

void PrintPolynomial(PolyNode *poly)
{
    if (poly == NULL)
    {
        cout << "0" << endl;
        return;
    }

    PolyNode *p = poly;
    int first = 1;
    while (p != NULL)
    {
        if (p->coefficient > 0 && !first)
        {
            cout << " + ";
        }
        else if (p->coefficient < 0)
        {
            cout << (first ? "-" : " - ");
        }

        int absCoef = p->coefficient < 0 ? -p->coefficient : p->coefficient;

        if (p->exponent == 0)
        {
            cout << absCoef;
        }
        else if (p->exponent == 1)
        {
            if (absCoef != 1)
            {
                cout << absCoef;
            }
            cout << "x";
        }
        else
        {
            if (absCoef != 1)
            {
                cout << absCoef;
            }
            cout << "x^" << p->exponent;
        }

        first = 0;
        p = p->next;
    }
    cout << endl;
}

void FreePolynomial(PolyNode *poly)
{
    PolyNode *p = poly, *temp;
    while (p != NULL)
    {
        temp = p->next;
        free(p);
        p = temp;
    }
}

int main()
{
    printf("=== 创建第一个多项式 A ===\n");
    PolyNode *pa = CreatePolynomial();

    printf("=== 创建第二个多项式 B ===\n");
    PolyNode *pb = CreatePolynomial();

    printf("\nA = ");
    PrintPolynomial(pa);
    printf("B = ");
    PrintPolynomial(pb);

    PolyNode *result = AddPolynomial(pa, pb);
    printf("A + B = ");
    PrintPolynomial(result);

    FreePolynomial(pa);
    FreePolynomial(pb);
    FreePolynomial(result);
    return 0;
}