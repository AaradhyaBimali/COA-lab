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

/* Logical Shift Left of AQ */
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

    if(divisor == 0)
    {
        printf("Division by zero is not possible.\n");
        return 0;
    }

    if(divident < 0 || divident > 255 || divisor < 0 || divisor > 255)
    {
        printf("Enter only 8-bit unsigned numbers (0-255).\n");
        return 0;
    }

    toBinary(divisor, M);

    for(i = 0; i < 8; i++)
        minusM[i] = M[i];

    complement2(minusM);

    toBinary(divident, Q);

    printf("\nInitial Values\n");
    printf("A = ");
    printArray(A);

    printf("\nQ = ");
    printArray(Q);

    printf("\nM = ");
    printArray(M);
    printf("\n");

    for(i = 0; i < 8; i++)
    {
        printf("\nStep %d\n", i + 1);

        printf("Shift Left AQ\n");
        ASL(A, Q);

        printf("A = ");
        printArray(A);

        printf("\nQ = ");
        printArray(Q);

        printf("\nA = A - M\n");
        addBinary(A, minusM);

        printf("A = ");
        printArray(A);

        if(A[0] == 1)
        {
            printf("\nA is negative -> Restore\n");

            Q[7] = 0;

            addBinary(A, M);

            printf("A = ");
            printArray(A);
        }
        else
        {
            printf("\nA is positive\n");

            Q[7] = 1;
        }

        printf("\nQ = ");
        printArray(Q);

        printf("\n");
    }

    printf("\nFinal Quotient (Binary): ");
    printArray(Q);

    printf("\nFinal Remainder (Binary): ");
    printArray(A);

    printf("\n\nQuotient = %d", binaryToDecimal(Q));
    printf("\nRemainder = %d\n", binaryToDecimal(A));

    return 0;
}
