/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_verylong.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: samudgal <samudgal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 13:06:29 by samudgal          #+#    #+#             */
/*   Updated: 2026/05/13 18:13:50 by samudgal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "get_next_line.h"
#include <fcntl.h>
#define BUFFER_SIZE 100 //only keep as -D BUFFER_SIZE=n in header file

char	*find_extract_newline(char *stash) //it finds newline, extracts it, allocates memory
{
	int		i;
	int		len;
	int		j;
	char	*new_line;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	len = 0;
	while (stash[i] && (stash[i] != '\n'))
		i++;
	if (stash[i] == '\n')
		len = i + 2; //for characters '\0' && '\n' 
	else
		len = i + 1; //for characters '\0' which means EOF 
	// printf("newline addr: %p\n", new_line);
	new_line = malloc(sizeof(char) * len);
	if (!new_line)
		return (NULL);
	j = 0;
	while (j <= i && stash[j]) //this loop is copying from stash into new_line
	{
		new_line[j] = stash[j];
		j++;
	}
	// printf("newline addr: %p\n", new_line);
	new_line[j] = '\0';
	return (new_line);
}

char	*update_stash(char *stash)
{
	int		i;
	int		j;
	char	*new_stash;

	i = 0;
	j = 0;

	while (stash && stash[i] != '\n') //find the nextline
		i++;
	// printf("stash addr5: %p\n", stash);
	if (stash[i] == '\n')
		i++;
	if (!stash[i]) //if reached eof
	{
		// free(stash); //free the stash which would be empty, thats why it is !stash[i]
		return (NULL);
	}
	// printf("stash addr6: %p\n", stash);
	new_stash = malloc(sizeof(char) * ((ft_strlen(stash) - i) + 1)); //new stash is the rest after the cut out of newline, strlen(stash) - (before the pointer i) + '\0' space
	// printf("stash addr7: %p\n", stash);
	// printf("newstash addr8: %p\n", new_stash);
	while (stash[i]) //while there is something to copy in stash
	{
		new_stash[j] = stash[i]; //new_stash from first index starts taking elements from stash from its first index
		j++;
		i++;
	}
	new_stash[j] = '\0'; //terminate new stash
	free (stash); //free the old stash that was recieved
	// printf("stash addr after free: %p\n", stash);
	// printf("newstash addr after free: %p\n", new_stash);
	return (new_stash);
}

char	*make_stash(int fd, char *stash)
{
	char	*tmp;
	char	*buffer;

	while (read_bytes > 0 && !(ft_strchr(stash, '\n'))) //check if no new line in stash and still read_bytes are left
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		tmp = ft_strjoin(stash, buffer); //to continue updating the stash
		free(stash); //if above line returns null, i'll lose memory.
		stash = tmp;
	}
	if (!stash) //why do i make sure stash is NULL before putting in the buffer...? so it doesnt overwrite? does buffer contain leftover after sending next line to stash? does stash create the stdout where we see next line in terminal? i could still do srjoin if stash is null...
		stash = ft_strdup(buffer);
	else
	{
		tmp = ft_strjoin(stash, buffer); //to continue updating the stash
		free(stash); //if above line returns null, i'll lose memory.
		stash = tmp;
	}
	
	return (stash);
}

char	*get_next_line(int fd)
{
	static char *stash; //the stash thats stores current read from what has been sent to stdout and what is left
	char		*buffer; //temp byte container, fd is source this is dest
	int			read_bytes;//the return value of read function, which tells how mnay bytes read
	char		*next_line;
	
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);

	buffer = malloc(BUFFER_SIZE + 1);//initialize the buffer memory

	read_bytes = read(fd, buffer, BUFFER_SIZE); //use read to access the file descriptior, keep the read in buffer, read in the fd uptil buffer_size bytes
	if (read_bytes <= 0) //if reading is 0 or less(eg -1), return NULL
	{
		free(buffer);
		return NULL;
	}
	
	buffer[read_bytes] = '\0';  // to create that output into string, add null terminator to the buffer memory which right now ends with \n
	// printf("buffer : %s\n", buffer);
	// printf("stash addr1: %p\n", stash);
	stash = make_stash(fd, stash, buffer, read_bytes);
	
	// printf("stash addr2: %p\n", stash);
	
	// printf("stash addr3: %p\n", stash);
	//after stash is updated i need to check where it had \n and from that point i need to update stash... but then stash will lose data... can i find another variable where i copy stash uptill \n and return that variable
	// printf("stash : %s\n", stash);
	next_line = find_extract_newline(stash); 
	free(buffer);
	stash = update_stash(stash);
	if (!stash) //trying because core dumped
		return (next_line);
	// printf("stash addr4: %p\n", stash);
	// printf("newline addr last: %p\n", next_line);
	return (next_line);
}

int	main(void)
{
	int		fd = open("starwars.txt", O_RDONLY); //how do i find the int of this file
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