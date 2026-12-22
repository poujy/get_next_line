/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line_utils.c                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/26 09:33:19 by username         #+#    #+#              */
/*   Updated: 2026/12/22 09:58:46 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	gnl_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i] != '\0')
		i++;
	return (i);
}

char	*gnl_strchr(const char *str, int ch)
{
	if (str == NULL)
		return (NULL);
	while (*str && *str != (char) ch)
		str++;
	if (*str == (char) ch)
		return ((char *) str);
	return (NULL);
}

char	*gnl_substr(const char *s, size_t start, size_t len)
{
	size_t	n;
	char	*res;
	size_t	s_len;

	s_len = gnl_strlen(s);
	n = 0;
	if (!s)
		return (NULL);
	if (start >= s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	res = malloc(len + 1);
	if (res == NULL)
		return (NULL);
	while (n < len)
	{
		res[n] = s[start + n];
		n++;
	}
	res[n] = '\0';
	return (res);
}

static size_t	copy(char *dst, char *src, size_t pos)
{
	size_t	i;

	i = 0;
	while (src && src[i] != '\0')
	{
		dst[pos + i] = src[i];
		i++;
	}
	return (pos + i);
}

char	*gnl_strjoin(char *s1, char *s2)
{
	size_t	a;
	size_t	b;
	size_t	pos;
	char	*res;

	a = gnl_strlen(s1);
	b = gnl_strlen(s2);
	res = malloc((a + b) + 1);
	if (res == NULL)
	{
		free(s1);
		return (NULL);
	}
	pos = copy(res, s1, 0);
	pos = copy(res, s2, pos);
	res[pos] = '\0';
	free(s1);
	return (res);
}
