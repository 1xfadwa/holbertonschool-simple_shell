#include "shell.h"

/**
 * print_env - prints the current environment, one variable per line
 */
void print_env(void)
{
	int i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);
}

/**
 * handle_builtin - runs the command if it is a built-in of the shell
 * @args: NULL-terminated array: the command followed by its arguments
 * @line: buffer used by getline, freed before the shell exits
 * @status: address of the exit status of the shell
 *
 * Return: 1 if a built-in was executed, 0 if the command is not a built-in
 */
int handle_builtin(char **args, char *line, int *status)
{
	if (strcmp(args[0], "exit") == 0)
	{
		free(args);
		free(line);
		exit(*status);
	}
	if (strcmp(args[0], "env") == 0 && args[1] == NULL)
	{
		print_env();
		*status = 0;
		return (1);
	}
	return (0);
}
