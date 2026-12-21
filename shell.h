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

extern char **environ;

int read_command(char **line, size_t *len, char **cmd);
int run_command(char *cmd, char *prog);

#endif /* SHELL_H */
