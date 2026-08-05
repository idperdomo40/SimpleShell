# SimpleShell

A basic Unix-style command-line shell written in C, built to understand how a shell actually works under the hood — process creation, command execution, built-in commands, and inter-process communication through pipes.

## Features

- **Command execution** — runs any external program available on `PATH` (`ls`, `pwd`, `echo`, etc.) using `fork()` and `execvp()`.
- **Built-in commands**:
  - `cd <path>` — changes the shell's working directory
  - `exit` — cleanly exits the shell and frees allocated history
  - `history` — displays the last 10 commands entered
- **Piping** — supports connecting two commands with `|` (e.g. `ls -la | grep txt`), implemented with `pipe()` and `dup2()` to redirect one process's output into another's input.
- **Command history** — stores the last 10 commands in a fixed-size circular buffer, with dynamic memory allocated per entry and freed on exit.

## How it works

1. The shell prints a prompt and reads a line of input with `fgets`.
2. The line is tokenized on spaces with `strtok` into an array of arguments.
3. If the tokens contain a built-in (`cd`, `exit`, `history`), it's handled directly in the parent process — built-ins have to run in the shell's own process, since a child process changing its own directory wouldn't affect the shell itself.
4. Otherwise, the shell checks for a `|` token. If found, the argument list is split into two commands and run through `executePipe()`; if not, the single command runs through `executeCommand()`.
5. `executeCommand()` calls `fork()` to create a child process, then `execvp()` in the child to replace that process's memory with the requested program. The parent waits on the child with `waitpid()` before printing the next prompt.
6. `executePipe()` creates a pipe with `pipe()`, forks two child processes, and uses `dup2()` to redirect the first command's stdout into the pipe and the second command's stdin from the pipe, so data flows from the first command directly into the second.

## Build & Run

```bash
make        # builds the shell to build/myshell
make run    # builds (if needed) and runs the shell
make clean  # removes the compiled binary
```

## Example usage

```
myshell> pwd
/home/user/SimpleShell
myshell> ls -la | grep .c
-rw-r--r-- 1 user user  3210 Aug  5 main.c
myshell> history
1 pwd
2 ls -la | grep .c
myshell> cd ..
myshell> exit
```

## Known limitations

- Argument arrays (`args`, `command1`, `command2`) are fixed at 10 tokens — no bounds checking if input exceeds that.
- Only supports a single pipe per line (`cmd1 | cmd2`); chained pipes (`cmd1 | cmd2 | cmd3`) aren't supported yet.
- No support for I/O redirection (`>`, `<`) or background processes (`&`).

## What I learned

This project was mainly about understanding `fork`/`exec`/`wait` and how a pipe actually connects two processes at the file-descriptor level, rather than just calling library functions that hide that mechanism. Debugging the pipe-splitting logic (making sure the shell finds the actual position of `|` rather than assuming a fixed index) was the trickiest part of getting this right.

This project was mainly about understanding fork/exec/wait and how a pipe actually connects two processes at the file-descriptor level, rather than just calling library functions that hide that mechanism. Debugging the pipe-splitting logic (making sure the shell finds the actual position of | rather than assuming a fixed index) was the trickiest part of getting this right.
