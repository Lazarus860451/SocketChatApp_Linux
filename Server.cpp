#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 1234

void printError(const std::string& operationName) {
    std::cerr << operationName << " failed with error " << errno << ": "
              << std::strerror(errno) << std::endl;
}

//创建服务器/Create server
int create_serverSocket() {
    //1.创建空的socket/Create empty socket
    int server_fd = socket(AF_INET,SOCK_STREAM,0);
    if (-1 == server_fd) {
        printError("socket");
        return -1;
    }
    //2.绑定IP地址和port/Bind IP address and port
    struct sockaddr_in address;
    address.sin_family =AF_INET;
    address.sin_port =htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;//绑定本地任意ip/Bind to any local IP
    if (-1 == bind(server_fd, (struct sockaddr*)&address, sizeof(address))) {
        printError("bind");
        close(server_fd);
        return -1;
    }
    //3.开始监听/Start listening
    if (-1 == listen(server_fd, 10)) {
        printError("listen");
        close(server_fd);
        return -1;
    }
    return server_fd;
}

int main()
{
    int server_fd = create_serverSocket();
    std::cout << "Waiting for client connection..." << std::endl;
    //等待客户端连接/Wait for client connection
    int client_fd = accept(server_fd,NULL,NULL);
    if (client_fd == -1) {
        printError("accept");
        close(server_fd);
        return -1;
    }
    std::cout << "Client connected successfully!" << std::endl;

    //可以开始通信了/Can start communication now
    char readBuf[BUFFER_SIZE] = "";  //Allocate 1024 bytes of memory space for reading data

    while (true) {
        int valread = read(client_fd, readBuf, BUFFER_SIZE);
        if (valread == 0) {
            std::cout<<"The client is shut down normally\n";
            break;
        }
        else if(valread == -1)
        {
            printError("read");
            break;
        }
        else {
            readBuf[valread] = '\0';
            std::cout << "Received from client: " << readBuf << std::endl;

            // 检测是否收到PING命令/Check if received PING command
            if (strncmp(readBuf, "PING", 4) == 0) {
                std::cout << "Client sent PING, replying PONG..." << std::endl;
                if (send(client_fd, "PONG", 4, 0) == -1) {
                    printError("send");
                } else {
                    std::cout << "PONG sent to client" << std::endl;
                }
            }
        }
    }

    close(client_fd);
    close(server_fd);

    getchar();
    return 0;
}