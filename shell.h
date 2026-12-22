#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PROMPT "#cisfun$ "
#define DELIM " \t\n"

extern char **environ;

char **split_line(char *line);
int read_command(char **line, size_t *len, char ***args);
int run_command(char **args, char *prog);

#endif
