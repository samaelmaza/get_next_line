/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sreffers <sreffers@student.42madrid.c>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 19:16:06 by sreffers          #+#    #+#             */
/*   Updated: 2025/10/06 00:44:13 by sreffers         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// char	*extract_line_from_stash(char **stash)
// {
// 	int		i;
// 	char	*line;
// 	char	*temp;

// 	if (!stash || !*stash)
// 		return (NULL);
// 	i = 0;
// 	while ((*stash)[i] && (*stash)[i] != '\n')
// 		i++;
// 	if ((*stash)[i] == '\n')
// 		i++;
// 	line = ft_substr(*stash, 0, i);
// 	temp = ft_substr(*stash, i, ft_strlen(*stash + 1));
// 	free(*stash);
// 	if (ft_strlen(temp) == 0)
// 	{
// 		free(temp);
// 		*stash = NULL;
// 	}
// 	else
// 	{
// 		*stash = temp;
// 	}
// 	return (line);
// }

// char	*get_next_line(int fd)
// {
// 	static char	*stash;
// 	char		*tmp;
// 	char		*buffer;
// 	int			bytes_read;

// 	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
// 	if (!buffer)
// 		return (NULL);
// 	bytes_read = 1;
// 	while ((bytes_read) > 0 && (!stash || !ft_strchr(stash, '\n')))
// 	{
// 		buffer[bytes_read] = '\0';
// 		tmp = ft_strjoin(stash, buffer);
// 		free(stash);
// 		stash = tmp;
// 		bytes_read = read(fd, buffer, BUFFER_SIZE);
// 	}
// 	if (!stash || *stash == '\0')
// 		return (NULL);
// 	return (extract_line_from_stash(&stash));
// }

char	*ft_strfree(char **str)
{
	free(*str);
	*str = NULL;
	return (NULL);
}

char	*find_line(int fd, char *stash)
{
	int		bytes;
	char	*buffer;

	bytes = 1;
	buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_strfree(&stash));
	buffer[0] = 0;
	while (bytes > 0 && !ft_strchr(buffer, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes > 0)
		{
			buffer[bytes] = '\0';
			stash = ft_strjoin(stash, buffer);
		}
	}
	ft_strfree(&buffer);
	if (bytes == -1)
		return (ft_strfree(&stash));
	return (stash);
}

char	*extract_line(char **stash)
{
	char	*line;
	char	*temp;
	int		len;

	if (!*stash)
		return (NULL);
	if (ft_strchr(*stash, '\n'))
		len = (ft_strchr(*stash, '\n') - *stash) + 1;
	else
		len = ft_strlen(*stash);
	if (!ft_strchr(*stash, '\n') || (*stash)[len] == '\0')
		ft_strfree(stash);
	line = ft_substr(*stash, 0, len);
	temp = ft_substr(*stash, len, ft_strlen(*stash) - len);
	if (!temp)
		ft_strfree(stash);
	free(*stash);
	*stash = temp;
	if (!line)
		return (NULL);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0)
		return (NULL);
	if (!stash || (stash && !ft_strchr(stash, '\n')))
		stash = find_line(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(&stash);
	if (!line)
		return (NULL);
	return (line);
}

// #include <stdio.h>

// int main()
// {
// 	int		fd;
// 	//char	*line;

// 	fd = open("test.txt", O_RDONLY);
// 	if(fd == -1)
// 		return 1;
// 	printf("%s",get_next_line(fd));
// 	printf("%s",get_next_line(fd));
// 	printf("%s",get_next_line(fd));

// 	/*while((line = ft_get_next_line(fd)) != NULL)
// 	{
// 		printf("%s",line);
// 	}*/
// }
