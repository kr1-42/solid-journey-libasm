extern char *ft_strdup(char *s);
#include <stdlib.h>
#include <stdio.h>

int main()
{
    char *s = "meow";
    char *str = ft_strdup(s);
    printf("%s", str);
    free(str);
}
