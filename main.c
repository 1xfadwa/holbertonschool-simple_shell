#include "shell.h"

/**
 * main - simple UNIX command line interpreter (one-word commands)
 * @ac: argument count (unused)
 * @av: argument vector, av[0] is used in error messages
 *
 * Return: exit status of the last command executed
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char *cmd = NULL;
	size_t len = 0;
	int status = 0;
	int interactive;

	(void)ac;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
		{
			printf("%s", PROMPT);
			fflush(stdout);
		}
		if (read_command(&line, &len, &cmd) == -1)
			break;
		if (cmd == NULL)
			continue;
		status = run_command(cmd, av[0]);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
