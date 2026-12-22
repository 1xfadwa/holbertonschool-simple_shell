#include "shell.h"

/**
 * run_command - creates a child process and executes a command in it
 * @args: NULL-terminated array: the command followed by its arguments
 * @prog: name of the shell (argv[0]), used in error messages
 *
 * Return: exit status of the command
 */
int run_command(char **args, char *prog)
{
	pid_t pid;
	int status = 0;
	int code;

	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			code = (errno == EACCES) ? 126 : 127;
			perror(prog);
			_exit(code);
		}
	}
	else
	{
		wait(&status);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
