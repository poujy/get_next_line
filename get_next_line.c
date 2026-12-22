/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/20 12:01:23 by username         #+#    #+#              */
/*   Updated: 2026/12/22 11:55:00 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_loop(int fd, char *buf, char *stock)
{
	ssize_t	ret;

	ret = 1;
	while (ret > 0 && !gnl_strchr(stock, '\n'))
	{
		ret = read(fd, buf, BUFFER_SIZE);
		if (ret < 0)
		{
			free(stock);
			return (NULL);
		}
		buf[ret] = '\0';
		stock = gnl_strjoin(stock, buf);
		if (stock == NULL)
			return (NULL);
	}
	return (stock);
}

static char	*fill_stock(int fd, char *stock)
{
	char	*buf;

	buf = malloc(BUFFER_SIZE + 1);
	if (buf == NULL)
	{
		free(stock);
		return (NULL);
	}
	stock = read_loop(fd, buf, stock);
	free(buf);
	return (stock);
}

static char	*extract_line(char *stock)
{
	char	*nl;
	size_t	len;

	if (stock == NULL || stock[0] == '\0')
		return (NULL);
	nl = gnl_strchr(stock, '\n');
	if (nl)
		len = (nl - stock) + 1;
	else
		len = gnl_strlen(stock);
	return (gnl_substr(stock, 0, len));
}

static char	*clean_stock(char *stock)
{
	char	*nl;
	char	*res;
	size_t	start;

	if (stock == NULL)
		return (NULL);
	nl = gnl_strchr(stock, '\n');
	if (nl == NULL)
	{
		free(stock);
		return (NULL);
	}
	start = (size_t)(nl - stock) + 1;
	res = gnl_substr(stock, start, gnl_strlen(stock) - start);
	free(stock);
	return (res);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*stock;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stock = fill_stock(fd, stock);
	if (stock == NULL)
		return (NULL);
	line = extract_line(stock);
	if (line == NULL)
	{
		free(stock);
		stock = NULL;
		return (NULL);
	}
	stock = clean_stock(stock);
	return (line);
}
