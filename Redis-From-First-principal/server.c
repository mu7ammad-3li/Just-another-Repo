#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

static void msg(const char *msg)
{
    perror(msg);
}
static void do_somthing(int connfd)
{
    printf("do somthing\n");
    char rbuf[64] = {};
    ssize_t n =read(connfd, rbuf ,sizeof(rbuf)-1);
    if (n<0){
        msg ("Read() error");
        return ;
    }
    printf("Client says: %s\n", rbuf);
    char wbuf[]="World";
    write(connfd, wbuf, strlen(wbuf));


}
static void die(const char *msg)
{
    perror(msg);
}


int main()
{

    int fd = socket(AF_INET, SOCK_STREAM, 0);

    const int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234);     // port
    addr.sin_addr.s_addr = htonl(0); // wildcard IP 0.0.0.0
    int rv = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (rv)
    {
        die("bind()");
    }
    rv = listen(fd, SOMAXCONN);
        if (rv) { die("listen()"); }
    while (1){
        //accept 
        struct sockaddr_in client_addr= {};
        socklen_t addrlen = sizeof(client_addr);
        int connfd = accept (fd, (struct sockaddr *)&client_addr, &addrlen);
        if (connfd <0 )
        {
            continue;
        }
        do_somthing (connfd); 
        close(connfd); 

    }
    return 0;
}
