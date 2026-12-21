#include "shell.h"

/**
 * run_command - creates a child process and executes a command in it
 * @cmd: the command to execute (full path, no arguments)
 * @prog: name of the shell (argv[0]), used in error messages
 *
 * Return: exit status of the command
 */
int run_command(char *cmd, char *prog)
{
	pid_t pid;
	int status = 0;
	int code;
	char *argv[2];

	argv[0] = cmd;
	argv[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(cmd, argv, environ) == -1)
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
