#include <stdlib.h>
#include <stdio.h>

int main()
{
    int *p = NULL;

    // Allocate memory for 3 integers
    p = (int *)realloc(p, sizeof(int) * 3);

    // Check allocation success
    if (p == NULL)
    {
        printf("Initial memory allocation failed\n");
        return 1;
    }

    // Initialize first 3 elements
    for (int i = 0; i < 3; i++)
    {
        p[i] = (i + 1) * 10;  // 10, 20, 30
    }

    // Reallocate memory to hold 6 integers
    int *new_p = (int *)realloc(p, sizeof(int) * 6);
    if (new_p != NULL)
    {
        p = new_p;

        // Initialize remaining elements
        for (int i = 3; i < 6; i++)
        {
            p[i] = (i + 1) * 10;  // 40, 50, 60
        }

        // Print all elements
        for (int i = 0; i < 6; i++)
        {
            printf("p[%d] = %d\n", i, p[i]);
        }
    }
    else
    {
        printf("Memory reallocation failed\n");
        free(p);
        return 1;
    }

    // Free the memory
    free(p);
    p = NULL;

    return 0;
}
