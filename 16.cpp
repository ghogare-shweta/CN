
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed!";
        return 1;
    }

    int choice;
    char input[100];

    cout << "\n===== DNS LOOKUP PROGRAM =====\n";
    cout << "1. URL to IP Address\n";
    cout << "2. IP Address to URL\n";
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!";
        WSACleanup();
        return 0;
    }

    cout << "Enter URL or IP Address: ";
    cin >> input;

    if (choice == 1)
    {
        // URL to IP Address
        struct hostent *host = gethostbyname(input);

        if (host != NULL)
        {
            struct in_addr **addresses =
                (struct in_addr **)host->h_addr_list;

            cout << "IP Address: "
                 << inet_ntoa(*addresses[0]) << endl;
        }
        else
        {
            cout << "Invalid URL or hostname not found!";
        }
    }
    else
    {
        // IP Address to URL
        struct in_addr addr;

        if (inet_pton(AF_INET, input, &addr) != 1)
        {
            cout << "Invalid IP Address!";
        }
        else
        {
            struct hostent *host = gethostbyaddr(
                (char *)&addr, sizeof(addr), AF_INET
            );

            if (host != NULL)
            {
                cout << "URL/Host Name: "
                     << host->h_name << endl;
            }
            else
            {
                cout << "Hostname not found!";
            }
        }
    }

    WSACleanup();

    return 0;
}
