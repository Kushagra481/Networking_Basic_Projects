// client_server.cpp
// This program simulates a client-server interaction within a single file.
// It creates a server in the parent process and a client in the child process.
#include <iostream>       // For standard input/output operations.
#include <string>         // For using the std::string class.
#include <sys/socket.h>   // For socket programming functions like socket(), bind(), listen(), and accept().
#include <netinet/in.h>   // For Internet address family (AF_INET) structures like sockaddr_in.
#include <unistd.h>       // For the fork(), close(), and sleep() functions.
#include <arpa/inet.h>    // For the inet_addr() and inet_ntoa() functions.
#include <sys/wait.h>     // For the wait() function.

// Define constants for the port and buffer size.
const int PORT = 8080;
const int BUFFER_SIZE = 1024;
const char* SERVER_IP = "127.0.0.1"; // Loopback address for communication on the same machine.

// Function to handle the server logic.
void server_main() {
    // Step 1: Create a socket for the server.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        std::cerr << "Server Error: Could not create socket." << std::endl;
        return;
    }

    // Step 2: Set up the server's address structure and bind the socket.
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Server Error: Bind failed." << std::endl;
        close(server_socket);
        return;
    }

    // Step 3: Listen for incoming connections.
    if (listen(server_socket, 5) < 0) {
        std::cerr << "Server Error: Listen failed." << std::endl;
        close(server_socket);
        return;
    }

    std::cout << "Server: Listening on port " << PORT << "..." << std::endl;

    // Step 4: Accept a new client connection.
    sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        std::cerr << "Server Error: Accept failed." << std::endl;
        close(server_socket);
        return;
    }

    std::cout << "Server: Connection established with client." << std::endl;

    // Step 5: Receive a message from the client.
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received > 0) {
        std::cout << "Server: Received from client: " << buffer << std::endl;
    } else {
        std::cerr << "Server Error: Failed to receive data." << std::endl;
    }

    // Step 6: Send a response back to the client.
    std::string response_message = "Hello from the server!";
    send(client_socket, response_message.c_str(), response_message.length(), 0);
    std::cout << "Server: Sent response to client." << std::endl;

    // Step 7: Close sockets.
    close(client_socket);
    close(server_socket);
}

// Function to handle the client logic.
void client_main() {
    // Give the server a moment to start and begin listening.
    sleep(1);

    // Step 1: Create a socket for the client.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        std::cerr << "Client Error: Could not create socket." << std::endl;
        return;
    }

    // Step 2: Set up the server's address structure.
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Step 3: Connect to the server.
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Client Error: Connection failed." << std::endl;
        close(client_socket);
        return;
    }

    std::cout << "Client: Successfully connected to the server." << std::endl;

    // Step 4: Send a message to the server.
    std::string message = "Hi, this is the client!";
    send(client_socket, message.c_str(), message.length(), 0);
    std::cout << "Client: Sent message to server." << std::endl;

    // Step 5: Receive a response from the server.
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received > 0) {
        std::cout << "Client: Received from server: " << buffer << std::endl;
    } else {
        std::cerr << "Client Error: Failed to receive data." << std::endl;
    }

    // Step 6: Close the socket.
    close(client_socket);
}

int main() {
    // The fork() function creates a new process.
    // In the child process, fork() returns 0.
    // In the parent process, fork() returns the process ID of the child.
    pid_t pid = fork();

    if (pid < 0) {
        // This means fork() failed.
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
