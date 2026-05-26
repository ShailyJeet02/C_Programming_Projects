#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

// Structure for student record
struct Student
{
    int id;
    char name[50];
    float marks;
};

int main()
{
    WSADATA wsa;

    SOCKET serverSocket, clientSocket;

    struct sockaddr_in server, client;

    int clientSize;

    char choice[10];

    struct Student s;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Create socket
    serverSocket = socket(AF_INET,
                          SOCK_STREAM, 0);

    // Server details
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    // Bind socket
    bind(serverSocket,
        (struct sockaddr *)&server,
        sizeof(server));

    // Listen for client
    listen(serverSocket, 3);

    printf("Waiting for client...\n");

    clientSize = sizeof(struct sockaddr_in);

    // Accept connection
    clientSocket = accept(serverSocket,
                  (struct sockaddr *)&client,
                  &clientSize);

    printf("Client connected.\n");

    // File pointer
    FILE *fp;

    while(1)
    {
        // Receive choice from client
        recv(clientSocket, choice,
             sizeof(choice), 0);

        // -------------------------------
        // CREATE Record
        // -------------------------------
        if(strcmp(choice, "1") == 0)
        {
            recv(clientSocket,
                 (char *)&s,
                 sizeof(s), 0);

            fp = fopen("student.dat", "ab");

            fwrite(&s, sizeof(s), 1, fp);

            fclose(fp);

            send(clientSocket,
                 "Record Added",
                 20, 0);
        }

        // -------------------------------
        // READ Record
        // -------------------------------
        else if(strcmp(choice, "2") == 0)
        {
            fp = fopen("student.dat", "rb");

            while(fread(&s,
                  sizeof(s), 1, fp))
            {
                send(clientSocket,
                    (char *)&s,
                    sizeof(s), 0);
            }

            fclose(fp);
        }

        // Exit
        else if(strcmp(choice, "5") == 0)
        {
            break;
        }
    }

    closesocket(serverSocket);

    WSACleanup();

    return 0;
}