#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PROMPT "#cisfun$ "
#define DELIM " \t\n"

extern char **environ;

char **split_line(char *line);
int read_command(char **line, size_t *len, char ***args);
int run_command(char **args, char *prog);
char *get_path_value(void);
int is_file(char *path);
char *join_path(char *dir, size_t dir_len, char *cmd);
char *search_path(char *cmd);
int launch(char *path, char **args, char *prog);
int check_command(char **args, char *prog, int line_nb, int *status);
void print_env(void);
int handle_builtin(char **args, char *line, int *status);

#endif
