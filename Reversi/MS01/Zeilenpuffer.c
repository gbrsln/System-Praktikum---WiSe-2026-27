#include "sysprakClient.h"
#include <sys/socket.h>
#include <errno.h>

int readLine(int socket_fd, char *buffer, size_t size)
{
    size_t i = 0;
    char c;

    while (i < size -1) {
        ssize_t n = recv(socket_fd, &c, 1, 0);

        if (n <= 0)
            return n;
        
        if (c == '\n')
            break;
        
        buffer [i++] = c;
    }

    buffer[i] = '\0';
   
    if (i == size - 1) {
        errno = EMSGSIZE;
        return -1;
    }

    return 1;

}