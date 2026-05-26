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

    SOCKET clientSocket;

    struct sockaddr_in server;

    char choice[10];

    struct Student s;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Create socket
    clientSocket = socket(AF_INET,
                           SOCK_STREAM, 0);

    // Server details
    server.sin_family = AF_INET;

    server.sin_addr.s_addr =
    inet_addr("127.0.0.1");

    server.sin_port = htons(8888);

    // Connect to server
    connect(clientSocket,
           (struct sockaddr *)&server,
           sizeof(server));

    while(1)
    {
        printf("\n===== Mini Database =====");

        printf("\n1. Add Record");
        printf("\n2. View Record");
        printf("\n5. Exit");

        printf("\nEnter choice: ");
        gets(choice);

        // Send choice to server
        send(clientSocket,
             choice,
             strlen(choice)+1, 0);

        // ---------------------------
        // ADD Record
        // ---------------------------
        if(strcmp(choice, "1") == 0)
        {
            printf("Enter ID: ");
            scanf("%d", &s.id);

            getchar();

            printf("Enter Name: ");
            gets(s.name);

            printf("Enter Marks: ");
            scanf("%f", &s.marks);

            getchar();

            send(clientSocket,
                (char *)&s,
                sizeof(s), 0);

            recv(clientSocket,
                choice,
                sizeof(choice), 0);

            printf("%s\n", choice);
        }

        // ---------------------------
        // VIEW Records
        // ---------------------------
        else if(strcmp(choice, "2") == 0)
        {
            printf("\nStudent Records:\n");

            while(recv(clientSocket,
                 (char *)&s,
                 sizeof(s), 0))
            {
                printf("\nID: %d",
                       s.id);

                printf("\nName: %s",
                       s.name);

                printf("\nMarks: %.2f\n",
                       s.marks);

                break;
            }
        }

        // Exit
        else if(strcmp(choice, "5") == 0)
        {
            break;
        }
    }

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}