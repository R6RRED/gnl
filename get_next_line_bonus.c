
#include "get_next_line_bonus.h"

static char	*read_from_fd(int fd, char *str, char *buffer)
{
	ssize_t	nbytes;
	char	*temp;

	nbytes = read(fd, buffer, BUFFER_SIZE);
	while (nbytes > 0)
	{
		buffer[nbytes] = '\0';
		if (!str)
			str = ft_strdup("");
		if (!str)
			return (NULL);
		temp = ft_strjoin(str, buffer);
		if (!temp)
		{
			free(str);
			return (NULL);
		}
		free(str);
		str = temp;
		if (ft_strchr(str, '\n'))
			break ;
		nbytes = read(fd, buffer, BUFFER_SIZE);
	}
	if (nbytes < 0)
	{
		free(str);
		return (NULL);
	}
	return (str);
}

static char	*find_newline(char *line)
{
	int		i;
	char	*remainder;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	if (line[i] == '\0')
		return (NULL);
	remainder = ft_strdup(line + i + 1);
	if (!remainder || *remainder == '\0')
	{
		free(remainder);
		remainder = NULL;
	}
	line[i + 1] = '\0';
	return (remainder);
}

char	*get_next_line(int fd)
{
	static char	*str[FD_MAX];
	char		*buffer;
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	line = read_from_fd(fd, str[fd], buffer);
	free(buffer);
	if (!line)
	{
		free(str[fd]);
		str[fd] = NULL;
		return (NULL);
	}
	str[fd] = find_newline(line);
	return (line);
}
