#include "shell.h"

/**
 * get_path_value - finds the value of PATH in the environment
 *
 * Return: pointer to the value of PATH, or NULL if PATH is not set
 */
char *get_path_value(void)
{
	int i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * is_file - checks if a path exists and is a regular file
 * @path: path to check
 *
 * Return: 1 if it is a regular file, 0 otherwise
 */
int is_file(char *path)
{
	struct stat st;

	return (stat(path, &st) == 0 && S_ISREG(st.st_mode));
}

/**
 * join_path - builds the string "dir/cmd"
 * @dir: start of the directory name (not always NULL-terminated)
 * @dir_len: length of the directory name, 0 means current directory
 * @cmd: name of the command
 *
 * Return: newly allocated string, or NULL if the allocation fails
 */
char *join_path(char *dir, size_t dir_len, char *cmd)
{
	char *full;

	if (dir_len == 0)
	{
		dir = ".";
		dir_len = 1;
	}
	full = malloc(dir_len + strlen(cmd) + 2);
	if (full == NULL)
		return (NULL);
	memcpy(full, dir, dir_len);
	full[dir_len] = '/';
	strcpy(full + dir_len + 1, cmd);
	return (full);
}

/**
 * search_path - looks for a command in the directories of PATH
 * @cmd: name of the command, without any slash
 *
 * Return: newly allocated path of the command (an executable file if there
 * is one, else the first file that is not executable), or NULL if not found
 */
char *search_path(char *cmd)
{
	char *dir = get_path_value();
	char *full, *denied = NULL;
	size_t n;

	while (dir != NULL)
	{
		n = strcspn(dir, ":");
		full = join_path(dir, n, cmd);
		if (full != NULL && is_file(full))
		{
			if (access(full, X_OK) == 0)
			{
				free(denied);
				return (full);
			}
			if (denied == NULL)
			{
				denied = full;
				full = NULL;
			}
		}
		free(full);
		dir = (dir[n] == ':') ? dir + n + 1 : NULL;
	}
	return (denied);
}
