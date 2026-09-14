#include <stdio.h>
#include <stdlib.h>

int main()
{
    unsigned int limite, n1, n2, n3;
    scanf ("%u", &limite);
    n1 =1, n2 = 1;
    if (limite==1)
    {
        printf ("%u ", n1);
        printf ("%u ", n2);
    }
    else
    {
    printf ("%u ", n1);
    printf ("%u ", n2);
    while (n3<limite)
    {
        n3 = n1+n2;
        printf ("%u ", n3);
        n1= n2;
        n2= n3;
    }
    }
    return 0;
}