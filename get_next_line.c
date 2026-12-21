#include "get_next_line.h"

int check_string(char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (-2);
    while (str[i])
    {
        if (str[i] == '\n')
            return (i);
        i++;
    }
    return (-1);
}

char *get_next_line(int fd)
{
    static char *save;
    char        *buffer;
    char        *temp;
    char        *line;
    int         index;
    int         bytes;
    
    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
    if (!buffer)
        return (NULL);
    index = check_string(save);
    while (index < 0)
    {
        bytes = read(fd, buffer, BUFFER_SIZE);
        // printf("bytes: %d\n", bytes);
        if (bytes < 0)
        {
            free(buffer);
            free(save);
            save = NULL;
            return (NULL);
        }
        if (bytes == 0)
            break ;
        buffer[bytes] = '\0';
        temp = ft_strjoin(save, buffer);
        // printf("temp: %s\n", temp ? temp : "NULL");
        if (!temp)
        {
            free(buffer);
            return (NULL);
        }
        free(save);
        save = temp;
        index = check_string(save);
    }
    // printf("save: %s\n", save ? save : "NULL");
    free(buffer);
    if (!save || !save[0])
    {
        free(save);
        save = NULL;
        return (NULL);
    }
    index = check_string(save);
    if (index < 0)
        index = ft_strlen(save) - 1;
    line = extract_line(save, index);
    if (!line)
        return (NULL);
    temp = extract_remaining(save, index);
    if (!temp)
    {
        free(line);
        return (NULL);
    }
    free(save);
    save = temp;
    return (line);
}

// #include "get_next_line.h"
// #include <fcntl.h>
// #include <stdio.h>

// int main(void)
// {
//     int     fd;
//     char    *line;

//     fd = open("file.txt", O_RDONLY);
//     if (fd < 0)
//     {
//         perror("open");
//         return (1);
//     }
//     line = get_next_line(fd);
//     while (line != NULL)
//     {
//         printf("%s", line);
//         free(line);
//         line = get_next_line(fd);
//     }
//     close(fd);
//     return (0);
// }