/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sreffers <sreffers@student.42madrid.c>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 19:16:06 by sreffers          #+#    #+#             */
/*   Updated: 2025/10/03 01:21:31 by sreffers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*extract_line_from_stash(char **stash)
{
	int	i;

	i = 0;
	while((*stash)[i])
	{
		if((*stash)[i] == '\n')
		{
			write(1, "h", 1);
		}
		i++;
	}
	return *stash;
}

char	*ft_get_next_line(int fd)
{
	static char	*stash;
	char		buffer[1024];
	int			bytes_read;

	while((bytes_read = read(fd, buffer,1024)) > 0 && !ft_strchr(stash, '\n'))
	{
		buffer[bytes_read] = '\0';
		stash = ft_strjoin(stash, buffer);
	}
	if(!stash || *stash == '\0')
		return NULL;
	//return stash;
	return extract_line_from_stash(&stash);
}

#include <stdio.h>

int main()
{
	int		fd;
	//char	*line;

	fd = open("test.txt", O_RDONLY);
	if(fd == -1)
		return 1;
	printf("%s",ft_get_next_line(fd));
	/*while((line = ft_get_next_line(fd)) != NULL)
	{
		printf("%s",line);
	}*/
}
