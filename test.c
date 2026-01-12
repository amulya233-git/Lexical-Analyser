#include <stdio.h>

int main()   // ❌ Error fixed: extra ')' removed
{
    int arr[100];   // Declares an integer array of size 100 (unused)

    int num = '\t'; // '\t' is a tab character (ASCII value 9), not a number

    // Loop runs from i = 1 to i < 9 (since '\t' = 9)
    for(int i = 1; i < num; i++)
    {
        printf("Hello\n");  // Prints "Hello" multiple times
    }

    return 0;
}
