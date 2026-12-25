#include "shell.h"

/**
 * launch - creates a child process and executes a file found in PATH
 * @path: path of the file to execute
 * @args: NULL-terminated array: the command followed by its arguments
 * @prog: name of the shell (argv[0]), used in error messages
 *
 * Return: exit status of the command
 */
int launch(char *path, char **args, char *prog)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(prog);
		_exit(126);
	}
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}

/**
 * check_command - checks a command before a child process is created
 * @args: NULL-terminated array: the command followed by its arguments
 * @prog: name of the shell (argv[0]), used in error messages
 * @line_nb: number of the current line, used in error messages
 * @status: address of the exit status of the shell
 *
 * Description: a command without any slash is searched in PATH and executed.
 * An error is printed, without calling fork, if the command does not exist
 * or cannot be executed.
 *
 * Return: 0 if the command is a valid path that run_command must execute,
 * 1 if there is nothing left to do
 */
int check_command(char **args, char *prog, int line_nb, int *status)
{
	char *path = args[0], *error = "Permission denied";
	int slash = (strchr(args[0], '/') != NULL);

	*status = slash ? 126 : 127;
	if (!slash)
		path = search_path(args[0]);
	if (path == NULL || access(path, F_OK) != 0)
	{
		error = "not found";
		*status = 127;
	}
	else if (is_file(path) && access(path, X_OK) == 0)
	{
		if (slash)
			return (0);
		*status = launch(path, args, prog);
		error = NULL;
	}
	if (error != NULL)
		fprintf(stderr, "%s: %d: %s: %s\n", prog, line_nb, args[0], error);
	if (!slash)
		free(path);
	return (1);
}
