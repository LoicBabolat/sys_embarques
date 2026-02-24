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