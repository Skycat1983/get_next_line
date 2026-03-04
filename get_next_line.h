/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helaouta <helaouta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 14:13:50 by helaouta          #+#    #+#             */
/*   Updated: 2026/01/20 11:34:14 by helaouta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4
# endif

char	*ft_strchr(const char *s, int c);
void	*ft_memmove(void *dest, const void *src, size_t n);
size_t	ft_strlen(const char *s);
char	*free_and_nullify(char **str1, int flag1, char **str2, int flag2);
char	*get_next_line(int fd);
char	*append_stash(char *stash, char *buffer);
char	*fill_stash(char *stash, int fd);
char	*reformat_stash(char *stash);
char	*extract_line(char *stash);

#endif
