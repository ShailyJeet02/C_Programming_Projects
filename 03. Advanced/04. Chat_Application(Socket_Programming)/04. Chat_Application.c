#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

// Required Windows socket library
#pragma comment(lib,"ws2_32.lib")

int main()
{
    WSADATA wsa;

    SOCKET clientSocket;

    struct sockaddr_in server;

    char message[200];

    // --------------------------------------------------
    // Initialize Winsock
    // --------------------------------------------------
    printf("Initializing Winsock...\n");

    WSAStartup(MAKEWORD(2,2), &wsa);

    // --------------------------------------------------
    // Create socket
    // --------------------------------------------------
    clientSocket = socket(AF_INET,
                          SOCK_STREAM, 0);

    if(clientSocket == INVALID_SOCKET)
    {
        printf("Socket creation failed!\n");
        return 1;
    }

    printf("Socket created successfully.\n");

    // --------------------------------------------------
    // Define server details
    // --------------------------------------------------
    server.sin_family = AF_INET;

    server.sin_addr.s_addr =
    inet_addr("127.0.0.1");

    server.sin_port = htons(8888);

    // --------------------------------------------------
    // Connect to server
    // --------------------------------------------------
    if(connect(clientSocket,
       (struct sockaddr *)&server,
       sizeof(server)) < 0)
    {
        printf("Connection failed!\n");
        return 1;
    }

    printf("Connected to server.\n");

    // --------------------------------------------------
    // Chat Loop
    // --------------------------------------------------
    while(1)
    {
        // Send message to server
        printf("\nClient: ");
        gets(message);

        send(clientSocket, message,
             strlen(message)+1, 0);

        if(strcmp(message, "exit") == 0)
            break;

        // Receive message from server
        recv(clientSocket, message,
             sizeof(message), 0);

        printf("Server: %s", message);

        if(strcmp(message, "exit") == 0)
            break;
    }

    // --------------------------------------------------
    // Close socket
    // --------------------------------------------------
    closesocket(clientSocket);

    WSACleanup();

    return 0;
}