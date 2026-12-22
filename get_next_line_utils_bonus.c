/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amel-bad <amel-bad@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:40:24 by amel-bad          #+#    #+#             */
/*   Updated: 2026/12/22 00:40:24 by amel-bad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*result;
	size_t	i;
	size_t	j;

	if (!s2)
		return (NULL);
	result = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (s1 && s1[i])
	{
		result[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
		result[i++] = s2[j++];
	result[i] = '\0';
	return (result);
}

char	*extract_line(char *save, int index)
{
	char	*line;
	int		i;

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

char	*extract_remaining(char *save, int index)
{
	char	*remaining;
	size_t	i;
	size_t	j;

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
