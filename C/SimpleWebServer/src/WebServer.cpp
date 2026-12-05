/********************************************************************************
            How to Use

    1.
        SimpleWebServer$ make

        SimpleWebServer$ ./main

        (C++ port only) An optional port number can be given, e.g., ./main 8081
    
    2.  Use nc as the client

        $ echo -e "GET / HTTP/1.1\r\nConnection: close\r\n\r\n" | nc localhost 8080

        HTTP/1.1 200 OK
        Server: Apache
        Connection: close
        Content-Type: text/html
        Content-Length: 134

        <html>
        <head>
        <meta http-equiv="refresh" content="1"></head>
        <body>
        <h1> Hello. Your ticket number is 00000015. </h1>
        </body>
        </html>


    3.  Open a browser as the client 

        http://localhost:8080

                                                            COMP9024

 ***********************************************************************************/

#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <cstring>     //memset(), strlen()
#include <string>      //std::string, std::to_string()
#include <mutex>       //std::mutex, std::lock_guard
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h> //htons()
#include <fcntl.h>     //fcntl()
#include <pthread.h>
#include <sys/time.h>
#include <signal.h>
#include "Stack.hpp"

constexpr int SERVER_PORT = 8080;
//constexpr int MAX_PENDING = 10;
constexpr int BUFFER_SIZE = 1024;

// mutual exclusive
static std::mutex counterMutex;
// ticket counter
static long counter = 0;

// mutual exclusive
static std::mutex stackMutex;

// a data stack to store the thread IDs of the threads that have finished
static Stack *pStack = nullptr;

// write() all the bytes (a single write() might write fewer bytes than requested)
static void write_all(int client_sock, const char *buf, size_t len) {
    while (len > 0) {
        ssize_t n = write(client_sock, buf, len);
        if (n <= 0) {
            return;
        }
        buf += n;
        len -= n;
    }
}

static void write_one_line(int client_sock, const std::string &msg) {
    write_all(client_sock, msg.c_str(), msg.size());
    write_all(client_sock, "\r\n", 2);
}


static void do_error(const char *msg) {
    perror(msg);
    delete pStack;
    pStack = nullptr;
    exit(-1);
}

/*
    Chrome will send two HTTP requests:
    
    Favorite icon 

        GET /favicon.ico HTTP/1.1

    Default URL

        GET / HTTP/1.1

    We only handle the default URL in this simple web server.
 */
static void *run(void *arg) {
    int client_sock = (int) ((long) arg);
    char responseBuf[BUFFER_SIZE];
    char inputBuf[BUFFER_SIZE];
    const std::string defaultRequest = "GET / HTTP/1.1";

    memset(inputBuf, 0, BUFFER_SIZE);
    // leave the last byte as '\0'
    ssize_t nRead = read(client_sock, inputBuf, BUFFER_SIZE - 1);
    (void) nRead;
    bool isDefaultURL = false;
    if (std::string(inputBuf).compare(0, defaultRequest.size(), defaultRequest) == 0) {
        isDefaultURL = true;
    } 
    
    long ticketNum = 0;

    // 1. HTTP response line
    if (isDefaultURL) {
        write_one_line(client_sock, "HTTP/1.1 200 OK");
        {
            // lock_guard unlocks the mutex automatically at the end of this block (RAII)
            std::lock_guard<std::mutex> lock(counterMutex);
            counter++;
            ticketNum = counter;
        }
    } else {
        write_one_line(client_sock, "HTTP/1.1 404 Not Found");
    }

    // 2. HTTP response headers
    write_one_line(client_sock, "Server: Apache");
    write_one_line(client_sock, "Connection: close");
    write_one_line(client_sock, "Content-Type: text/html");
    if (isDefaultURL) {
        snprintf(responseBuf, BUFFER_SIZE, "<html>\n"
                    "<head>\n"
                    "<meta http-equiv=\"refresh\" content=\"1\">"
                    "</head>\n"
                    "<body>\n"
                    "<h1> Hello. Your ticket number is %08ld. </h1>\n"
                    "</body>\n"
                    "</html>\n", ticketNum);
    } else {
        snprintf(responseBuf, BUFFER_SIZE, "<html>\n"
                    "<head>\n"
                    "</head>\n"
                    "<body>\n"
                    "<h1> 404 Not Found </h1>\n"
                    "</body>\n"
                    "</html>\n");
    }
    write_one_line(client_sock, "Content-Length: " + std::to_string(strlen(responseBuf)));
    write_all(client_sock, "\r\n", 2);

    // 3. HTTP response body
    write_one_line(client_sock, responseBuf);
    // close the socket
    close(client_sock);

    pthread_t tid = pthread_self();

    {
        std::lock_guard<std::mutex> lock(stackMutex);
#if 0
        // Output the HTTP request from the browser
        printf("%s\n", inputBuf);
#endif
        pStack->Push(tid);
    }

    return nullptr;
}

int main(int argc, char **argv) {
    int serv_sock, client_sock;
    // (C++ port only) an optional port number, e.g., ./main 8081
    int port = SERVER_PORT;
    if (argc > 1) {
        port = atoi(argv[1]);
    }
    struct sockaddr_in server_addr, client_addr;
    // ignore the SIGPIPE signal
    signal(SIGPIPE, SIG_IGN);

    // create a data stack to store the thread IDs of the threads that have finished
    pStack = new Stack();

    if ((serv_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        do_error("socket() failed");
    }
    
    /*
    SO_REUSEADDR

        https://stackoverflow.com/questions/3229860/what-is-the-meaning-of-so-reuseaddr-setsockopt-option-linux
     */
    int enabled = 1;
    if ( setsockopt(serv_sock, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(int)) < 0) {
        do_error("setsockopt() failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    if (bind(serv_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        do_error("bind() failed");
    }

    if (listen(serv_sock, SOMAXCONN) < 0) {
        do_error("listen() failed");
    }

    socklen_t addr_len = sizeof(client_addr);
    while (true) {

        client_sock = accept(serv_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("accept() failed");
            continue;
        }
        // Handle the HTTP request in a worker thread
        pthread_t worker;
        if (pthread_create(&worker, nullptr, run, (void *) ((long) client_sock)) != 0) {
            do_error("pthread_create() failed");
        }
        // call pthread_join() to do some clean-up operations for the threads that have finished
        {
            std::lock_guard<std::mutex> lock(stackMutex);
            while (!pStack->IsEmpty()) {
                pthread_t tid = pStack->Pop();
                pthread_join(tid, nullptr);
            }
#if 0
            char client_name[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &client_addr.sin_addr.s_addr, client_name, sizeof(client_name));
            printf("Hello: %s/%d\n", client_name, ntohs(client_addr.sin_port));
#endif
        }
    }

    delete pStack;
    return 0;
}



