#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 256
#define PROMPT_SIZE 64

int main(void)
{
    const char welcome[] =
        "Bienvenue dans le Shell ENSEA.\n"
        "Pour quitter, tapez 'exit'.\n";
    char prompt[PROMPT_SIZE] = "enseash % "; //without "\n" to stay in the same line
    const char exit_cmd[] = "exit";

    write(STDOUT_FILENO, welcome, sizeof(welcome) - 1); //"sizeof(welcome)-1" to skip the final :"\0"

    // q2c loop to display the prompt again after each command
    while (1) {
        write(STDOUT_FILENO, prompt, strnlen(prompt, sizeof(prompt)));

        // q2a read the user command
        char command[BUFFER_SIZE]; // reserve space for the command the user types
        ssize_t read_bytes = read(STDIN_FILENO, command, sizeof(command) - 1); // read input and store the number of bytes read

        if (read_bytes < 0) {
            const char error[] = "Failed to read the command.\n";
            write(STDERR_FILENO, error, sizeof(error) - 1);
            return EXIT_FAILURE;
        }

        if (read_bytes == 0) {
            break; // no input to process
        }

        // replace '\n' with '\0' so execlp gets a valid command name
        if (command[read_bytes - 1] == '\n') {
            command[read_bytes - 1] = '\0';
        } else {
            command[read_bytes] = '\0';
        }

        if (command[0] == '\0') {
            continue; // the user only pressed Enter
        }

        // q3 exit the shell if the user types "exit"
        if (strncmp(command, exit_cmd, sizeof(exit_cmd)) == 0) {
            break;
        }

        // q2b execute a simple command (without arguments)
        pid_t pid = fork();

        if (pid < 0) {
            const char error[] = "Failed to create a child process.\n";
            write(STDERR_FILENO, error, sizeof(error) - 1);
            return EXIT_FAILURE;
        }

        if (pid == 0) {
            // child process executes the command
            execlp(command, command, (char *)NULL);

            // this part runs only if execlp fails
            const char error[] = "Failed to execute the command.\n";
            write(STDERR_FILENO, error, sizeof(error) - 1);
            _exit(EXIT_FAILURE);
        }

        // q4 wait for the child and update the prompt with exit code or signal
        int status = 0;
        if (waitpid(pid, &status, 0) < 0) { // parent process waits for the child to finish
            return EXIT_FAILURE;
        }

        if (WIFEXITED(status)) {
            snprintf(prompt, sizeof(prompt), "enseash [exit:%d] %% ", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            snprintf(prompt, sizeof(prompt), "enseash [sign:%d] %% ", WTERMSIG(status));
        }
    }

    // q3 display goodbye message before exiting
    const char goodbye[] = "Bye bye...\n";
    write(STDOUT_FILENO, goodbye, sizeof(goodbye) - 1);

    return 0;
}