#include "shell.h"

/**
 * read_command - reads one line from stdin and extracts its first word
 * @line: address of the buffer used by getline
 * @len: address of the size of that buffer
 * @cmd: where to store the command (NULL if the line is empty)
 *
 * Return: -1 on end of file (or error), 0 otherwise
 */
int read_command(char **line, size_t *len, char **cmd)
{
	ssize_t nread;

	nread = getline(line, len, stdin);
	if (nread == -1)
		return (-1);

	*cmd = strtok(*line, " \t\n");
	return (0);
}
