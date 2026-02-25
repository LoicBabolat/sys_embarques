#include "utils.h"

int string_length(char *string, int max_length)
{
    int length = 0;
    while (string[length] != '\0' && length < max_length)
    {
        length++;
    }
    return length;
}

int count_digits(int num)
{
    if (num == 0)
        return 1;
    int count = 0;
    while (num > 0)
    {
        count++;
        num /= 10;
    }
    return count;
}

// Compare two strings for equality up to a given length
int streq(char *a, char *b, int len)
{
    if (len < 1)
        return 0;
    for (int i = 0; i < len; i++)
    {
        if (a[i] != b[i])
            return 0;
    }
    return 1;
}