#include <stdio.h>

void complement2(int a[])
{
    int i;

    for(i = 0; i < 8; i++)
    {
        if(a[i] == 0)
            a[i] = 1;
        else
            a[i] = 0;
    }

    int carry = 1;

    for(i = 7; i >= 0; i--)
    {
        if(a[i] + carry == 2)
        {
            a[i] = 0;
            carry = 1;
        }
        else
        {
            a[i] = a[i] + carry;
            carry = 0;
        }
    }
}

void toBinary(int num, int bin[])
{
    int i;

    for(i = 7; i >= 0; i--)
    {
        bin[i] = num % 2;
        num /= 2;
    }
}

void printArray(int a[])
{
    int i;

    for(i = 0; i < 8; i++)
        printf("%d", a[i]);
}

void addBinary(int A[], int B[])
{
    int i, carry = 0;

    for(i = 7; i >= 0; i--)
    {
        int sum = A[i] + B[i] + carry;
        A[i] = sum % 2;
        carry = sum / 2;
    }
}

void ASL(int A[], int Q[])
{
    int i;

    A[0] = A[1];
    A[1] = A[2];
    A[2] = A[3];
    A[3] = A[4];
    A[4] = A[5];
    A[5] = A[6];
    A[6] = A[7];
    A[7] = Q[0];

    for(i = 0; i < 7; i++)
        Q[i] = Q[i + 1];

    Q[7] = 0;
}

int binaryToDecimal(int a[])
{
    int i;
    int value = 0;

    for(i = 0; i < 8; i++)
        value = value * 2 + a[i];

    return value;
}

int main()
{
    int M[8], minusM[8], Q[8], A[8] = {0};
    int divisor, divident;
    int i;

    printf("Enter divident: ");
    scanf("%d", &divident);

    printf("Enter divisor: ");
    scanf("%d", &divisor);
    toBinary(divisor, M);

    for(i = 0; i < 8; i++)
        minusM[i] = M[i];

    complement2(minusM);

    toBinary(divident, Q);


    for(i = 0; i < 8; i++)
    {
        ASL(A, Q);

        if(A[0] == 1)
        {
            addBinary(A, M);
        }
        else
        {
			addBinary(A,minusM);
        }
        
        if(A[0] == 1)
        {
            Q[7] = 0;
        }
        else
        {
			Q[7]=1;
        }
    }
    
    if(A[0] == 1)
        {
            addBinary(A, M);
        }

    printf("\nFinal Quotient (Binary): ");
    printArray(Q);

    printf("\nFinal Remainder (Binary): ");
    printArray(A);

    printf("\n\nQuotient = %d", binaryToDecimal(Q));
    printf("\nRemainder = %d\n", binaryToDecimal(A));

    return 0;
}
