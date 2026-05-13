/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: samudgal <samudgal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 17:11:40 by samudgal          #+#    #+#             */
/*   Updated: 2026/05/13 17:40:21 by samudgal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"
#define BUFFER_SIZE 3


char	*get_next_line(fd)
{
	int		read_bytes;
	char	*buffer;
	char	*stash;
	
	buffer = malloc(BUFFER_SIZE + 1);
	read_bytes = read(fd, buffer, BUFFER_SIZE);
	if (read_bytes == -1)
		return (NULL);
	return (stash);
}

int	main(void)
{
	int		fd = open("text.txt", O_RDONLY); //how do i find the int of this file
	char	*line = get_next_line(fd);

	if (fd == -1)
		return (1);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close (fd);
	return (0);
}