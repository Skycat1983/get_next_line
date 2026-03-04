/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helaouta <helaouta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 09:49:22 by helaouta          #+#    #+#             */
/*   Updated: 2026/01/20 11:41:24 by helaouta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./get_next_line_bonus.h"
#include <stdlib.h>
#include <unistd.h>

char	*append_stash(char *stash, char *buffer)
{
	ssize_t	s_len;
	ssize_t	b_len;
	char	*temp;

	s_len = 0;
	if (stash)
		s_len = ft_strlen(stash);
	b_len = ft_strlen(buffer);
	temp = malloc(s_len + b_len + 1);
	if (!temp)
	{
		return (NULL);
	}
	if (stash)
		ft_memmove(temp, stash, s_len);
	ft_memmove(temp + s_len, buffer, b_len);
	temp[s_len + b_len] = '\0';
	free(stash);
	return (temp);
}

char	*fill_stash(char *stash, int fd)
{
	char	*buffer;
	ssize_t	bytes;
	char	*tmp;

	buffer = malloc((ssize_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!stash || !ft_strchr(stash, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free_and_nullify(&buffer, 1, NULL, 0));
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		tmp = append_stash(stash, buffer);
		if (!tmp)
			return (free_and_nullify(&buffer, 1, NULL, 0));
		stash = tmp;
	}
	free(buffer);
	return (stash);
}

char	*reformat_stash(char *stash)
{
	char	*newline_ptr;
	char	*rem;
	ssize_t	stash_len;
	ssize_t	rem_len;

	if (!stash)
		return (NULL);
	newline_ptr = ft_strchr(stash, '\n');
	if (!newline_ptr)
		return (NULL);
	stash_len = ft_strlen(stash);
	rem_len = stash_len - ((newline_ptr - stash) + 1);
	rem = (char *)malloc(rem_len + 1);
	if (!rem)
		return (NULL);
	ft_memmove(rem, newline_ptr + 1, rem_len);
	rem[rem_len] = '\0';
	free(stash);
	return (rem);
}

char	*extract_line(char *stash)
{
	char	*newline_ptr;
	char	*line;
	ssize_t	line_len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	newline_ptr = ft_strchr(stash, '\n');
	if (newline_ptr)
		line_len = (newline_ptr - stash) + 1;
	else
		line_len = ft_strlen(stash);
	line = (char *)malloc(line_len + 1);
	if (!line)
		return (NULL);
	ft_memmove(line, stash, line_len);
	line[line_len] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*tmp_stash;
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (free_and_nullify(&stash[fd], 1, NULL, 0));
	tmp_stash = fill_stash(stash[fd], fd);
	if (!tmp_stash)
		return (free_and_nullify(&stash[fd], 1, NULL, 0));
	stash[fd] = tmp_stash;
	line = extract_line(stash[fd]);
	if (!line)
		return (free_and_nullify(&stash[fd], 1, NULL, 0));
	if (ft_strchr(stash[fd], '\n'))
	{
		tmp_stash = reformat_stash(stash[fd]);
		if (!tmp_stash)
			return (free_and_nullify(&line, 1, &stash[fd], 1));
		stash[fd] = tmp_stash;
	}
	else
	{
		free_and_nullify(&stash[fd], 1, NULL, 0);
	}
	return (line);
}
