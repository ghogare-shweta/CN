
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // TCP SERVER
    SOCKET tcpServer = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(tcpServer, (sockaddr*)&addr, sizeof(addr));
    listen(tcpServer, 5);

    cout << "TCP Server waiting..." << endl;

    SOCKET client = accept(tcpServer, NULL, NULL);

    char buffer[1024] = {0};
    int n = recv(client, buffer, sizeof(buffer) - 1, 0);

    if (n > 0) {
        cout << "TCP Message: " << buffer << endl;
    }

    closesocket(client);
    closesocket(tcpServer);

    // UDP SERVER
    SOCKET udpServer = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in udpAddr;
    udpAddr.sin_family = AF_INET;
    udpAddr.sin_port = htons(9090);
    udpAddr.sin_addr.s_addr = INADDR_ANY;

    bind(udpServer, (sockaddr*)&udpAddr, sizeof(udpAddr));

    cout << "UDP Server waiting..." << endl;

    sockaddr_in sender;
    int senderSize = sizeof(sender);

    n = recvfrom(udpServer, buffer, sizeof(buffer) - 1, 0,
                 (sockaddr*)&sender, &senderSize);

    if (n > 0) {
        buffer[n] = '\0';
        cout << "UDP Message: " << buffer << endl;
    }

    closesocket(udpServer);
    WSACleanup();

    return 0;
}
