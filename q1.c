#include <unistd.h>

int main(void)
{
    const char message[] =
        "Bienvenue dans le Shell ENSEA.\n"
        "Pour quitter, tapez 'exit'.\n"
        "enseash % "; //without "/n" to stay in the same line

    write(STDOUT_FILENO, message, sizeof(message) - 1); //"sizeof(message)-1" to skip the final :"/0"
    return 0;
}
