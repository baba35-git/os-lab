
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char *argv[]) {

    int fd1, fd2, n;
    char buf[1000];

    struct dirent *e;
    DIR *d;

    if (argc < 2) {
        printf("Usage:\n");
        printf("./process ls\n");
        printf("./process cp source dest\n");
        printf("./process rm file\n");
        printf("./process mv source dest\n");
        return 1;
    }

    if (!strcmp(argv[1], "ls")) {

        d = opendir(".");

        while ((e = readdir(d)))
            printf("%s\n", e->d_name);

        closedir(d);
    }

    else if (!strcmp(argv[1], "cp") && argc == 4) {

        fd1 = open(argv[2], O_RDONLY);

        fd2 = open(argv[3], O_WRONLY | O_CREAT | O_TRUNC, 0644);

        while ((n = read(fd1, buf, sizeof(buf))) > 0)
            write(fd2, buf, n);

        close(fd1);
        close(fd2);
    }

    else if (!strcmp(argv[1], "rm") && argc == 3)
        unlink(argv[2]);

    else if (!strcmp(argv[1], "mv") && argc == 4)
        rename(argv[2], argv[3]);

    else
        printf("Invalid command or arguments\n");

    return 0;
}
