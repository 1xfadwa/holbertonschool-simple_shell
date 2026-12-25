# C - Simple Shell

A simple UNIX command line interpreter written in C as part of the Holberton School curriculum.

Project done in teams of 2 people.

**Team:** Saad Oshun, Fadwa Barnawi

---

## Description

`simple_shell` is a minimal re-implementation of the UNIX shell (`/bin/sh`).
It displays a prompt, reads a command typed by the user, executes it in a child
process, and displays the prompt again once the command has finished.

The project is a way to understand how a real shell works under the hood:
processes, system calls, the environment, and how a program is launched
from another program.

## How it works

The shell runs a loop:

1. Display the prompt (only when the input comes from a terminal).
2. Read a line with `getline`. On end of file (`Ctrl+D`) the shell exits.
3. Split the line into words: the command and its arguments (spaces, tabs and
   the new line are ignored; an empty line is skipped).
4. If the command is a built-in (`exit` or `env`), run it directly in the shell.
5. Otherwise find the file to execute. A command that contains a `/` is used as
   it is; any other command is searched in the directories of `PATH`.
   If it does not exist, print an error: `fork` is **not** called.
6. Create a child process with `fork`.
7. In the child, run the command with `execve`, passing the current
   environment (`environ`).
8. In the parent, wait for the child to finish, then go back to step 1.

## Features (version 1.0)

- Displays a prompt and waits for a command.
- Executes commands given by their path (for example `/bin/ls`).
- Searches the commands in the `PATH` (for example `ls`).
- Handles command lines with arguments (for example `ls -l /tmp`).
- Built-in `exit`: exits the shell (its arguments are ignored).
- Built-in `env`: prints the current environment.
- Passes the environment to the executed program.
- Handles errors: if the executable cannot be found, an error message is
  printed in the same format as `sh` and the prompt is displayed again.
- Handles the end of file condition (`Ctrl+D`).
- Works in interactive and non-interactive mode.

### Not implemented (yet)

- Other built-in commands (`cd`, `setenv`, `unsetenv`, ...)
- Arguments of the built-in `exit`
- Special characters (`"`, `'`, `` ` ``, `\`, `*`, `&`, `#`), semicolons, pipes, redirections

## Requirements

- Ubuntu 20.04 LTS
- `gcc`
- Code written in the Betty style
- No memory leaks
- Only the allowed functions and system calls of the project

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```sh
$ ./hsh
#cisfun$ /bin/ls
AUTHORS    builtins.c  hsh      launch.c  man_1_simple_shell  shell.h
README.md  exec.c      input.c  main.c    path.c
#cisfun$ ls -d /tmp
/tmp
#cisfun$ qwerty
./hsh: 3: qwerty: not found
#cisfun$ exit
$
```

### Non-interactive mode

```sh
$ echo "ls -d /tmp" | ./hsh
/tmp
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
$ cat commands.txt | ./hsh
```

In non-interactive mode no prompt is displayed.

## Exit status

| Status | Meaning |
|--------|---------|
| `0` | The last command succeeded |
| `126` | The file given by its path is not executable (permission denied) |
| `127` | The command was not found |

## Files

| File | Description |
|------|-------------|
| `shell.h` | Header file: includes, prompt macro, `environ`, prototypes |
| `main.c` | `main` function: the prompt / read / execute loop |
| `input.c` | `read_command`, `split_line`: read a line and split it into words |
| `path.c` | `search_path` and its helpers: search a command in the `PATH` |
| `launch.c` | `check_command`, `launch`: check a command before `fork`, run the commands found in the `PATH` |
| `builtins.c` | `handle_builtin`, `print_env`: the built-ins `exit` and `env` |
| `exec.c` | `run_command`: `fork`, `execve` and `wait` for the commands given by their path |
| `README.md` | This file |
| `man_1_simple_shell` | Manual page of the shell |
| `AUTHORS` | List of contributors |

## Allowed functions and system calls

All functions from `string.h`, `access`, `chdir`, `close`, `closedir`, `execve`,
`exit`, `_exit`, `fflush`, `fork`, `free`, `getcwd`, `getline`, `getpid`,
`isatty`, `kill`, `malloc`, `open`, `opendir`, `perror`, `printf`, `fprintf`,
`vfprintf`, `sprintf`, `putchar`, `read`, `readdir`, `signal`, `stat`, `lstat`,
`fstat`, `strtok`, `wait`, `waitpid`, `wait3`, `wait4`, `write`.

## Authors

- Saad Oshun
- Fadwa Barnawi

See the [AUTHORS](AUTHORS) file for the full list of contributors.
