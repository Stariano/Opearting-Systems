#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        // Wrong number of arguments
        fprintf(stderr, "Usage: %s <filename> <mode>\n", argv[0]);
        return -1;
    }

    char *filename = argv[1];
    // Convert the mode argument from string to an integer (interpreted as octal)
    mode_t mode = strtol(argv[2], NULL, 8);

    // Save the current umask and set it to 0 temporarily.
    mode_t old_umask = umask(0);

    // Create the file with the specified mode.
    int fd = open(filename, O_WRONLY | O_CREAT | O_EXCL, mode);
    if (fd == -1) {
        perror("Error creating file");
        // Restore the umask before exiting
        umask(old_umask);
        return -1;
    }

    // We want to double-check permissions:
    if (chmod(filename, mode) == -1) {
        perror("Error setting permissions");
        close(fd);
        umask(old_umask);
        return -1;
     }

    // Close the file.
    if (close(fd) == -1) {
        perror("Error closing file");
        umask(old_umask);
        return -1;
    }

    // Restore the previous umask.
    umask(old_umask);

    return 0;
}

