#include <stdlib.h>
#include <stdio.h>

#define LSH_RL_BUFSIZE 1024
#define TRUE 1
#define FALSE 0
#define NULL_CHARACTER '\0'

int main(int argc, char **argv) 
{
    // Load config files if any
    // Run command loop
    lsh_loop();
    // Perform any shutdown/cleanup
    return EXIT_SUCCESS;
}

void lsh_loop(void)
{
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        // Read: read the command from stdin
        line = lsh_read_line();
        // Parse: separate the command string into a program and arguments
        args = lsh_split_line(line);
        // Execute: run the parsed command
        status = lsh_execute(args);

        free(line);
        free(args);
    } while(status);
}

char *lsh_read_line(void)
{
    int bufsize = LSH_RL_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;
    
    if (!buffer) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        // Read a character
        c = getchar();
        // If we hit EOF, replace it with a null character and return
        if (c == EOF || c == '\n') {
            buffer[position++] = NULL_CHARACTER;
            return buffer;
        } else {
            buffer[position++] = c;
        }

        // If we have exceed the buffer, reallocate
        if (position >= bufsize) {
            bufsize += LSH_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if (!buffer) {
                fprintf(stderr, "lsh: allocation error\n");
                free(buffer);
                exit(EXIT_FAILURE);
            }
        }
    }
}