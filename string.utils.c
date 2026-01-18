#include "fractol.h"

int ftstrncmp(char *s1, char *s2, int n)
{
    if (NULL == s1 || NULL == s2 || n <= 0)
        return (0);
    while (*s1 == *s2 && n > 0 && *s1 != '\0')
    {
        ++s1;
        ++s2;
        --n;
    }
    return (*s1 - *s2);

}

void putsts_fd(char *s, int fd)
{
    if (NULL == s || fd < 0)
        return ;
    if (*s != '\0')
    {
        write (fd, s, 1);
        putsts_fd(s + 1, fd); // recursion opt to the next one
    }
}
