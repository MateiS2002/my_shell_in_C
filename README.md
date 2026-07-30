# My Shell in C

A small Unix-like shell written in C as a learning project. It reads commands, splits them into arguments, launches programs using `fork()` and `execvp()`, and waits for them to finish.

## Demo

![Shell Demo](assets/shell_demo.gif)

## Features

- Runs programs available in the system `PATH`
- Supports command-line arguments separated by whitespace
- Includes the built-in commands `cd`, `help`, `clear`, and `exit`
- Uses dynamically allocated buffers for reading and parsing input

The `clear` built-in is an addition I made using ANSI escape sequences. It should be run in a terminal emulator that supports them; an IDE Run console may not clear correctly.

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/myshell_in_C
```

This shell is intentionally simple and does not implement features such as pipes, redirection, command history, quoting, or job control.

## Credits

This project is based on Stephen Brennan's tutorial, [Write a Shell in C](https://brennan.io/2015/01/16/write-a-shell-in-c/). The original shell structure and implementation are his; my addition is the `clear` built-in.
