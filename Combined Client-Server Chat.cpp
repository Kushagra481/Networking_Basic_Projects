// programiz_chat.cpp
// A combined C++ program that runs both a server and a client
// by using the fork() system call.

#include <iostream>       // For standard input/output operations.
#include <string>         // For using the std::string class.
#include <sys/socket.h>   // For socket programming functions.
#include <netinet/in.h>   // For Internet address family (IPv4) structures.
#include <unistd.h>       // For fork(), close(), and sleep().
#include <arpa/inet.h>    // For inet_addr() and htons() functions.
#include <sys/wait.h>     // For the wait() function.
#include <cstring>        // For C-style string functions like memset.

// Define constants for the port and buffer size.
const int PORT = 8080;
const int BUFFER_SIZE = 1024;
const char* SERVER_IP = "127.0.0.1"; // Loopback address for communication on the same machine.

// This function contains the server's logic.
void server_main() {
    // Step 1: Create the server socket.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        std::cerr << "Server Error: Could not create socket." << std::endl;
        return;
    }

    // Step 2: Bind the socket to the local address and port.
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Server Error: Bind failed." << std::endl;
        close(server_socket);
        return;
    }

    // Step 3: Listen for an incoming client connection.
    if (listen(server_socket, 5) < 0) {
        std::cerr << "Server Error: Listen failed." << std::endl;
        close(server_socket);
        return;
    }
    std::cout << "Server: Listening on port " << PORT << "..." << std::endl;

    // Step 4: Accept the client connection. This call will wait until a client connects.
    sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        std::cerr << "Server Error: Accept failed." << std::endl;
        close(server_socket);
        return;
    }

    std::cout << "Server: Connection established with client." << std::endl;
    std::cout << "Starting chat. Type 'quit' to exit." << std::endl;

    // Start a continuous loop to send and receive messages.
    char buffer[BUFFER_SIZE];
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);

        // Receive data from the client.
        ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) break;
        std::cout << "Client: " << buffer << std::endl;
        if (std::string(buffer) == "quit") break;

        // Send a response to the client.
        std::string server_message;
        std::cout << "Server: ";
        std::getline(std::cin, server_message);
        send(client_socket, server_message.c_str(), server_message.length(), 0);
        if (server_message == "quit") break;
    }

    // Step 5: Close sockets.
    close(client_socket);
    close(server_socket);
}

// This function contains the client's logic.
void client_main() {
    // Give the server a moment to start up.
    sleep(1);

    // Step 1: Create the client socket.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        std::cerr << "Client Error: Could not create socket." << std::endl;
        return;
    }

    // Step 2: Set up the server's address.
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Step 3: Connect to the server.
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Client Error: Connection failed. Make sure the server is running." << std::endl;
        close(client_socket);
        return;
    }
    std::cout << "Client: Successfully connected to the server." << std::endl;
    std::cout << "Starting chat. Type 'quit' to exit." << std::endl;

    // Start a continuous loop to send and receive messages.
    char buffer[BUFFER_SIZE];
    while (true) {
        // Send a message to the server.
        std::string client_message;
        std::cout << "Client: ";
        std::getline(std::cin, client_message);
        send(client_socket, client_message.c_str(), client_message.length(), 0);
        if (client_message == "quit") break;

        // Receive the response from the server.
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) break;
        std::cout << "Server: " << buffer << std::endl;
    }

    // Step 4: Close the socket.
    close(client_socket);
}

int main() {
    // The fork() function creates a new process.
    // In the child process, fork() returns 0.
    // In the parent process, fork() returns the process ID of the child.
    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Fork failed." << std::endl;
        return 1;
    }

    if (pid == 0) {
        // This is the child process. It will run the client code.
        client_main();
    } else {
        // This is the parent process. It will run the server code.
        server_main();
        // The parent waits for the child process to finish before exiting.
        wait(NULL);
    }

    return 0;
}
