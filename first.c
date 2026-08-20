#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char prod[MAX][20];
char first[20];
int n;

int isNonTerminal(char c)
{
    return (c >= 'A' && c <= 'Z');
}

int exists(char c, int k)
{
    int i;

    for (i = 0; i < k; i++)
    {
        if (first[i] == c)
            return 1;
    }

    return 0;
}

void FIRST(char c, int *k)
{
    int i;
    char s;

    if (!isNonTerminal(c))
    {
        if (!exists(c, *k))
            first[(*k)++] = c;
        return;
    }

    for (i = 0; i < n; i++)
    {
        if (prod[i][0] == c)
        {
            s = prod[i][2];

            if (s == '#')
            {
                if (!exists('#', *k))
                    first[(*k)++] = '#';
            }
            else if (isNonTerminal(s))
            {
                FIRST(s, k);
            }
            else
            {
                if (!exists(s, *k))
                    first[(*k)++] = s;
            }
        }
    }
}

int main()
{
    int i, k;
    char ch;

    printf("Enter number of productions: ");

    scanf("%d", &n);

    printf("Enter productions:\n");
    printf("Use # for epsilon (example: E=#)\n");

    for (i = 0; i < n; i++)
    {
        scanf("%s", prod[i]);
    }

    while (1)
    {
        printf("\nEnter non-terminal (0 to exit): ");

        scanf(" %c", &ch);

        if (ch == '0')
            break;

        k = 0;

        FIRST(ch, &k);

        printf("FIRST(%c) = { ", ch);

        for (i = 0; i < k; i++)
        {
            printf("%c ", first[i]);
        }

        printf("}\n");
    }

    return 0;
}
