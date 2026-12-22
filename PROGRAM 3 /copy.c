#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int fd1, fd2, n;
    char buffer[1024];

    fd1 = open("source.txt", O_RDONLY);

    if (fd1 < 0)
    {
        perror("Source file error");
        return 1;
    }

    fd2 = open("dest.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd2 < 0)
    {
        perror("Destination file error");
        close(fd1);
        return 1;
    }

    while ((n = read(fd1, buffer, sizeof(buffer))) > 0)
    {
        int written = 0;

        while (written < n)
        {
            int w = write(fd2, buffer + written, n - written);

            if (w < 0)
            {
                perror("Write error");
                close(fd1);
                close(fd2);
                return 1;
            }

            written += w;
        }
    }

    if (n < 0)
        perror("Read error");
    else
        printf("File copied successfully\n");

    close(fd1);
    close(fd2);

    return 0;
}
