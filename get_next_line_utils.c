#include"get_next_line.h"

size_t ft_strlen(const char *str)
{
    size_t i;

    i = 0;

    if (!str)
    return (0);

    while (str[i])
        i++;
    return (i);
}

char *ft_strjoin(char const *s1, char const *s2)
{
    char    *result;
    size_t  i;
    size_t  j;

    if (!s2)
        return (NULL);
    result = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
    if (!result)
        return (NULL);
    i = 0;
    while (s1 &&s1[i])
    {
        result[i] = s1[i];
        i++;
    }
    j = 0;
    while (s2[j])
    {
        result[i + j] = s2[j];
        j++;
    }
    result[i + j] = '\0';
    return (result);
}

size_t ft_strlcat(char *dst, const char *src, size_t size)
{
    size_t  dst_len;
    size_t  src_len;
    size_t  i;

    dst_len = ft_strlen(dst);
    src_len = ft_strlen(src);
    if (size <= dst_len)
        return (size + src_len);
    i = 0;
    while (src[i] && (dst_len + i + 1) < size)
    {
        dst[dst_len + i] = src[i];
        i++;
    }
    dst[dst_len + i] = '\0';
    return (dst_len + src_len);
}

char *extract_line(char *save, int index)
{
    char    *line;
    int     i;

    line = malloc(index + 2);
    if (!line)
        return (NULL);
    i = 0;
    while (i <= index)
    {
        line[i] = save[i];
        i++;
    }
    line[i] = '\0';
    return (line);
}

char *extract_remaining(char *save, int index)
{
    char    *remaining;
    int     i;
    int     j;

    remaining = malloc(ft_strlen(save + index + 1) + 1);
    if (!remaining)
        return (NULL);
    i = index + 1;
    j = 0;
    while (save[i])
        remaining[j++] = save[i++];
    remaining[j] = '\0';
    return (remaining);
}
