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
3. Extract the command from the line (leading and trailing spaces/tabs and the
   new line are ignored; an empty line is skipped).
4. Create a child process with `fork`.
5. In the child, run the command with `execve`, passing the current
   environment (`environ`).
6. In the parent, wait for the child to finish with `wait`, then go back to step 1.

## Features (version 0.1)

- Displays a prompt and waits for a command.
- Executes commands given by their **full path** (for example `/bin/ls`).
- Commands are made of **one word only** (no arguments).
- Passes the environment to the executed program.
- Handles errors: if the executable cannot be found, an error message is
  printed and the prompt is displayed again.
- Handles the end of file condition (`Ctrl+D`).
- Works in interactive and non-interactive mode.

### Not implemented (yet)

- Command arguments
- Search in the `PATH`
- Built-in commands (`exit`, `env`, ...)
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
README.md  exec.c  hsh  input.c  main.c  shell.h
#cisfun$ ls
./hsh: No such file or directory
#cisfun$ ^D
$
```

### Non-interactive mode

```sh
$ echo "/bin/ls" | ./hsh
README.md  exec.c  hsh  input.c  main.c  shell.h
$ cat commands.txt | ./hsh
```

In non-interactive mode no prompt is displayed.

## Exit status

| Status | Meaning |
|--------|---------|
| `0` | The last command succeeded |
| `126` | The command was found but is not executable (permission denied) |
| `127` | The command was not found |

## Files

| File | Description |
|------|-------------|
| `shell.h` | Header file: includes, prompt macro, `environ`, prototypes |
| `main.c` | `main` function: the prompt / read / execute loop |
| `input.c` | `read_command`: reads a line and extracts the command |
| `exec.c` | `run_command`: `fork`, `execve` and `wait` |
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
