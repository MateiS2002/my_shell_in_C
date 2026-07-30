#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MSH_RL_BUFFER_SIZE 1024
#define MSH_TOK_BUFFER_SIZE 64
#define MSH_TOK_DELIMITER " \t\r\n\a"

/*
  Function Declarations for builtin shell commands:
 */
int msh_cd(char **args);
int msh_help(char **args);
int msh_exit(char **args);
int msh_clear(char **args);

/*
  List of builtin commands, followed by their corresponding functions.
 */
char *builtin_str[] = {
    "cd",
    "help",
    "exit",
    "clear"
  };

int (*builtin_func[]) (char **) = {
    &msh_cd,
    &msh_help,
    &msh_exit,
    &msh_clear
  };

int msh_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

/*
  Builtin function implementations.
*/
int msh_cd(char **args)
{
    if (args[1] == NULL) {
        fprintf(stderr, "msh: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("msh");
        }
    }
    return 1;
}

int msh_help(char **args)
{
    int i;
    printf("Stanescu Matei's msh\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following are built in:\n");

    for (i = 0; i < msh_num_builtins(); i++) {
        printf("  %s\n", builtin_str[i]);
    }

    printf("Use the man command for information on other programs.\n");
    return 1;
}

/*
 * Here i used some tricks from my other project the terminal-time  https://github.com/MateiS2002/terminal-time clock
 * where i used ANSI escape codes. x1B with a backslash is the ESC escape code here are some useful ones:
 * https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797
 *
 * So   ESC[2J - erase entire screen
 *      ESC[H  - move cursor to home position (0,0)
 *
 * Make sure to force flush the buffer so that the escape sequence is sent immediately.
 */
int msh_clear(char **args) {
    printf("\x1B[2J\x1B[H");
    fflush(stdout);
    return 1;
}

int msh_exit(char **args)
{
    return 0;
}

int msh_launch(char ** args);

int msh_execute(char **args) {
    int i;

    if (args[0] == NULL) {
        //an empty command was entered.
        return 1;
    }

    for (i = 0; i < msh_num_builtins(); i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }

    return msh_launch(args);
}

int msh_launch(char **args) {
    pid_t pid;
    pid_t wpid;
    int status;

    pid = fork();
    if (pid == 0) {
        //Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
    } else {
        //Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    
    return 1;
}

char **msh_split_line(char *line) {
    int buffer_size = MSH_RL_BUFFER_SIZE;
    int position = 0;
    char **tokens = malloc(buffer_size * sizeof(char *));
    char *token;

    if (!tokens) {
        fprintf(stderr, "msh_split_line: allocation of memory error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, MSH_TOK_DELIMITER);
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= buffer_size) {
            buffer_size += MSH_RL_BUFFER_SIZE;
            tokens = realloc(tokens, buffer_size * sizeof(char *));
            if (!tokens) {
                fprintf(stderr, "msh_split_line: allocation of memory error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, MSH_TOK_DELIMITER);
    }
    tokens[position] = NULL;
    return tokens;
}

// The challenge here is how much memory to allocate for the input, because we do not know in advance what the user inputs
// There is an implementation of this function in the stdio.h --> getLine()
char *msh_read_line(void) {
    int buff_size = MSH_RL_BUFFER_SIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * buff_size);
    int c;

    if (!buffer) {
        fprintf(stderr, "msh_read_line: allocation of memory error\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        //Read a character
        c = getchar();

        //If we hit EOF, replace it with a null char and return.
        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;

        //The reallocation process
        if (position >= buff_size) {
            buff_size += MSH_RL_BUFFER_SIZE;

            //TODO: possible improvement here for safety of the old buffer
            buffer = realloc(buffer, buff_size);
            if (!buffer) {
                fprintf(stderr, "msh_read_line: allocation of memory error\n");
                exit(EXIT_FAILURE);
            }
        }
    }

}

void msh_loop(void) {
    char *line;
    char **args;
    int status;

    //The idea of the loop is basically READ --> PARSE --> EXECUTE
    do {
        printf("> ");

        //Read: read the command from standard input
        line = msh_read_line();

        //Parse: Separate the command string into a program and arguments
        args = msh_split_line(line);

        //Run the parsed command
        status = msh_execute(args);

        free(line);
        free(args);
    } while (status);
}

int main(int argc, char **argv) {
    // Load configuration files, if any. For this project i did not implement conf files.

    // Run command loop.
    msh_loop();

    //perform any shutdown/cleanup. Nothing to see here.
    return EXIT_SUCCESS;
}
