#include <stdio.h>

int factorial(int n)
{
    int result = 1;
    do
    {
        result *= n;
        n - 1;
    } while (n > 1);

    return result;
}

void main()
{
    printf("factorial of %i is %i\n", factorial(14));
}

