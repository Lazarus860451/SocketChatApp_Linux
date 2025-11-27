#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 1234
#define SERVER_IP "127.0.0.1"

void printError(const std::string& operationName) {
    std::cerr << operationName << " failed with error " << errno << ": "
              << std::strerror(errno) << std::endl;
}

//创建服务器/Create server
int create_clientSocket() {
    //1.创建空的socket/Create empty socket
    int client_fd = socket(AF_INET,SOCK_STREAM,0);
    if (-1 == client_fd) {
        printError("socket");
        return -1;
    }
    //2.绑定IP地址和port/Bind IP address and port
    struct sockaddr_in server_address;
    server_address.sin_family =AF_INET;
    server_address.sin_port =htons(PORT);
    server_address.sin_addr.s_addr = inet_addr(SERVER_IP);//绑定本地任意ip/Bind to any local IP
    //3.连接服务器/Connect to server
    std::cout<<"connecting to server"<<SERVER_IP<<":"<< PORT<<"..."<<std::endl;

    if (-1 == connect(client_fd, (const struct sockaddr*)&server_address, sizeof(server_address))) {
        printError("connect");
        close(client_fd);
        return -1;
    }

    std::cout << "Connect successfully!" << std::endl;

    return client_fd;
}

int main()
{
    int client_fd = create_clientSocket();



    //可以开始通信了/Can start communication now
    char readBuf[BUFFER_SIZE] = "";  // readBuf是分配给读取内容的内存空间/readBuf is the memory space allocated for reading content
    std::cout << "\n==You can send messages to server==" << std::endl;
    std::cout << "PING to test server response" << std::endl;
    std::cout << "quit to exit program"<<std::endl;
    std::cout << "======================================"<<std::endl;

    // 通信循环/Communication loop
    while (true) {
        // 1. 用户输入/User input
        std::cout << "\nYou: ";
        std::string userInput;
        std::getline(std::cin, userInput);

        // 2. 检查是否退出/Check if need to exit
        if (userInput == "quit") {
            std::cout << "Goodbye!" << std::endl;
            break;
        }

        // 3. 发送消息到服务器/Send message to server
        if (send(client_fd, userInput.c_str(), userInput.length(), 0) == -1) {
            printError("send");
            break;
        }
        std::cout << "Sent: " << userInput << std::endl;

        // 4. 接收服务器回复（简单等待）/Receive server response (simple waiting)
        std::cout << "Waiting for server response..." << std::endl;
        int valread = read(client_fd, readBuf, BUFFER_SIZE - 1);

        if (valread == 0) {
            std::cout << "Server disconnected" << std::endl;
            break;
        }
        else if (valread == -1) {
            printError("read");
            break;
        }
        else {
            readBuf[valread] = '\0';
            std::cout << "Server: " << readBuf << std::endl;
        }
    }

    // 关闭连接/Close connection
    close(client_fd);
    return 0;
}