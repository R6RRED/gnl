/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amel-bad <amel-bad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:40:29 by amel-bad          #+#    #+#             */
/*   Updated: 2026/12/22 00:40:29 by amel-bad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	find_newline(char *str)
{
	int	i;

	if (!str)
		return (-2);
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

static char	*clear_save(char **save)
{
	free(*save);
	*save = NULL;
	return (NULL);
}

static char	*read_to_save(int fd, char *save)
{
	char	*buf;
	char	*tmp;
	ssize_t	bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (clear_save(&save));
	while (find_newline(save) < 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buf), clear_save(&save));
		if (bytes == 0)
			break ;
		buf[bytes] = '\0';
		tmp = ft_strjoin(save, buf);
		if (!tmp)
			return (free(buf), clear_save(&save));
		free(save);
		save = tmp;
	}
	free(buf);
	return (save);
}

char	*get_next_line(int fd)
{
	static char	*save;
	char		*line;
	char		*rest;
	int			idx;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = read_to_save(fd, save);
	if (!save || !save[0])
		return (clear_save(&save));
	idx = find_newline(save);
	if (idx < 0)
		idx = (int)ft_strlen(save) - 1;
	line = extract_line(save, idx);
	if (!line)
		return (clear_save(&save));
	rest = extract_remaining(save, idx);
	if (!rest)
		return (free(line), clear_save(&save));
	free(save);
	save = rest;
	return (line);
}
