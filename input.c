#include "shell.h"

/**
 * split_line - splits a line into an array of words
 * @line: the input line (modified by strtok)
 *
 * Return: NULL-terminated array of words, or NULL if the line has no word
 * or if the allocation fails
 */
char **split_line(char *line)
{
	char **args;
	char *copy, *tok;
	int n = 0, i = 0;

	copy = strdup(line);
	if (copy == NULL)
		return (NULL);
	tok = strtok(copy, DELIM);
	while (tok != NULL)
	{
		n++;
		tok = strtok(NULL, DELIM);
	}
	free(copy);
	if (n == 0)
		return (NULL);

	args = malloc(sizeof(char *) * (n + 1));
	if (args == NULL)
		return (NULL);
	tok = strtok(line, DELIM);
	while (tok != NULL)
	{
		args[i++] = tok;
		tok = strtok(NULL, DELIM);
	}
	args[i] = NULL;
	return (args);
}

/**
 * read_command - reads one line from stdin and splits it into words
 * @line: address of the buffer used by getline
 * @len: address of the size of that buffer
 * @args: where to store the array of words (NULL if the line is empty)
 *
 * Return: -1 on end of file (or error), 0 otherwise
 */
int read_command(char **line, size_t *len, char ***args)
{
	ssize_t nread;

	nread = getline(line, len, stdin);
	if (nread == -1)
		return (-1);

	*args = split_line(*line);
	return (0);
}
