#include "shell.h"

/**
 * main - simple UNIX command line interpreter
 * @ac: argument count (unused)
 * @av: argument vector, av[0] is used in error messages
 *
 * Return: exit status of the last command executed
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char **args = NULL;
	size_t len = 0;
	int status = 0;
	int interactive;
	int line_nb = 0;

	(void)ac;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
		{
			printf("%s", PROMPT);
			fflush(stdout);
		}
		if (read_command(&line, &len, &args) == -1)
			break;
		line_nb++;
		if (args == NULL)
			continue;
		if (handle_builtin(args, line, &status) ||
			check_command(args, av[0], line_nb, &status))
		{
			free(args);
			continue;
		}
		status = run_command(args, av[0]);
		free(args);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
