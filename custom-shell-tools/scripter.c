#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

const int max_line = 1024;
const int max_commands = 10;
#define max_args 15

// Tokenizes the given string 'linea' using delimiter 'delim'.
// Returns the number of tokens stored in 'tokens'.
int tokenizar_linea(char *linea, const char *delim, char *tokens[], int max_tokens) {
    int i = 0;
    char *token = strtok(linea, delim);
    while (token != NULL && i < max_tokens - 1) {
        tokens[i++] = token;
        token = strtok(NULL, delim);
    }
    tokens[i] = NULL;
    return i;
}

// fix_arguments:
// Processes an array of tokens (args) to join tokens that are enclosed in quotes.
// For example, given tokens: {"\"Hello", "World\"", ...}, this function will replace
// them with a single token: {"Hello World", ...}.
void fix_arguments(char *args[], int *n_args_ptr) {
    char *fixed[max_args];
    int newCount = 0;
    int i = 0;
    while (i < *n_args_ptr && newCount < max_args - 1) {
        if (args[i][0] == '"') { 
            // Start a quoted token.
            char buffer[max_line];
            buffer[0] = '\0';  // Initialize buffer to empty string.
            // Remove the leading quote.
            char *token = args[i];
            int len = strlen(token);
            if (token[len - 1] == '"' && len > 1) {
                // Token is complete within one word.
                strncpy(buffer, token + 1, len - 2);
                buffer[len - 2] = '\0';
            } else {
                // Concatenate tokens until a token ending with a quote is found.
                strcpy(buffer, token + 1); // skip the leading quote
                while (++i < *n_args_ptr) {
                    strcat(buffer, " ");
                    strcat(buffer, args[i]);
                    int tlen = strlen(args[i]);
                    if (args[i][tlen - 1] == '"') {
                        // Remove the trailing quote.
                        buffer[strlen(buffer) - 1] = '\0';
                        break;
                    }
                }
            }
            fixed[newCount++] = strdup(buffer);
        } else {
            // Regular token; copy as is.
            fixed[newCount++] = strdup(args[i]);
        }
        i++;
    }
    fixed[newCount] = NULL;
    // Copy back to args array.
    for (i = 0; i < newCount; i++) {
        args[i] = fixed[i];
    }
    args[newCount] = NULL;
    *n_args_ptr = newCount;
}

// Executes one line from the script file.
void execute_line(char *line) {
    char *commands[max_commands];
    char line_copy[max_line];
    strncpy(line_copy, line, max_line);
    line_copy[max_line - 1] = '\0';

    // Split the line into piped commands.
    int n_cmds = tokenizar_linea(line_copy, "|", commands, max_commands);
    if(n_cmds == 0) return;

    // Check for background execution in the last command.
    int bg = 0;
    char *ampersand = strchr(commands[n_cmds - 1], '&');
    if (ampersand != NULL) {
        bg = 1;
        *ampersand = '\0'; // Remove the '&'
    }

    // Create pipes if needed.
    int pipefds[2 * (n_cmds - 1)];
    for (int i = 0; i < n_cmds - 1; i++) {
        if (pipe(pipefds + i * 2) < 0) {
            perror("pipe");
            exit(EXIT_FAILURE);
        }
    }

    pid_t pids[n_cmds];

    // Process each command.
    for (int i = 0; i < n_cmds; i++) {
        // Trim leading whitespace.
        while (commands[i][0] == ' ' || commands[i][0] == '\t')
            commands[i]++;

        char cmd_copy[max_line];
        strncpy(cmd_copy, commands[i], max_line);
        cmd_copy[max_line - 1] = '\0';

        // Tokenize command into arguments.
        char *args[max_args];
        int n_args = tokenizar_linea(cmd_copy, " \t\n", args, max_args);
        if (n_args == 0)
            continue;
        // Fix quoted arguments.
        fix_arguments(args, &n_args);

        // Process redirections.
        char *in_file = NULL, *out_file = NULL, *err_file = NULL;
        for (int j = 0; j < n_args; j++) {
            if (args[j] == NULL)
                continue;
            if (strcmp(args[j], "<") == 0) {
                if (j + 1 < n_args) {
                    in_file = args[j + 1];
                    args[j] = NULL;
                    args[j + 1] = NULL;
                    j++;
                }
            } else if (strcmp(args[j], ">") == 0) {
                if (j + 1 < n_args) {
                    out_file = args[j + 1];
                    args[j] = NULL;
                    args[j + 1] = NULL;
                    j++;
                }
            } else if (strcmp(args[j], "!>") == 0) {
                if (j + 1 < n_args) {
                    err_file = args[j + 1];
                    args[j] = NULL;
                    args[j + 1] = NULL;
                    j++;
                }
            }
        }

        // Fork a child process for the command.
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            // Child process.
            if (i > 0) {
                if (dup2(pipefds[(i - 1) * 2], STDIN_FILENO) < 0) {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }
            if (i < n_cmds - 1) {
                if (dup2(pipefds[i * 2 + 1], STDOUT_FILENO) < 0) {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }
            if (i == 0 && in_file != NULL) {
                int fd_in = open(in_file, O_RDONLY);
                if (fd_in < 0) {
                    perror("open input file");
                    exit(EXIT_FAILURE);
                }
                if (dup2(fd_in, STDIN_FILENO) < 0) {
                    perror("dup2 input file");
                    exit(EXIT_FAILURE);
                }
                close(fd_in);
            }
            if (i == n_cmds - 1 && out_file != NULL) {
                int fd_out = open(out_file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (fd_out < 0) {
                    perror("open output file");
                    exit(EXIT_FAILURE);
                }
                if (dup2(fd_out, STDOUT_FILENO) < 0) {
                    perror("dup2 output file");
                    exit(EXIT_FAILURE);
                }
                close(fd_out);
            }
            if (err_file != NULL) {
                int fd_err = open(err_file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (fd_err < 0) {
                    perror("open error file");
                    exit(EXIT_FAILURE);
                }
                if (dup2(fd_err, STDERR_FILENO) < 0) {
                    perror("dup2 error file");
                    exit(EXIT_FAILURE);
                }
                close(fd_err);
            }
            for (int k = 0; k < 2 * (n_cmds - 1); k++) {
                close(pipefds[k]);
            }
            execvp(args[0], args);
            perror("execvp");
            exit(EXIT_FAILURE);
        } else {
            pids[i] = pid;
        }
    }
    for (int i = 0; i < 2 * (n_cmds - 1); i++) {
        close(pipefds[i]);
    }
    if (bg) {
        printf("%d\n", pids[n_cmds - 1]);
        fflush(stdout);
    } else {
        for (int i = 0; i < n_cmds; i++) {
            int status;
            waitpid(pids[i], &status, 0);
        }
    }
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <script_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    setbuf(stdout, NULL);
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    char buffer[max_line];
    if (fgets(buffer, max_line, fp) == NULL) {
        perror("fgets");
        exit(EXIT_FAILURE);
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    if (strcmp(buffer, "## Script de SSOO") != 0) {
        fprintf(stderr, "Error: The first line must be '## Script de SSOO'\n");
        exit(EXIT_FAILURE);
    }
    while (fgets(buffer, max_line, fp) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) {
            fprintf(stderr, "Error: Empty line encountered\n");
            exit(EXIT_FAILURE);
        }
        execute_line(buffer);
    }
    fclose(fp);
    return 0;
}

