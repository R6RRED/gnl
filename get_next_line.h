#ifndef GNL
#define GNL

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

// #define BUFF 10

char *get_next_line(int fd);
char *ft_strjoin(char const *s1, char const *s2);
size_t ft_strlcat(char *dst, const char *src, size_t size);
char *extract_remaining(char *save, int index);
char *extract_line(char *save, int index);
size_t ft_strlen(const char *str);



#endif