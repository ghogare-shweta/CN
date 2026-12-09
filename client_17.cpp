
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // TCP CLIENT
    SOCKET tcp = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(tcp, (sockaddr*)&server, sizeof(server)) == 0) {
        char msg[] = "Hello using TCP";
        send(tcp, msg, sizeof(msg), 0);

        cout << "TCP Message Sent!" << endl;
    } else {
        cout << "TCP Connection Failed!" << endl;
    }

    closesocket(tcp);

    // UDP CLIENT
    SOCKET udp = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver;
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9090);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    char msg2[] = "Hello using UDP";

    sendto(udp, msg2, sizeof(msg2), 0,
           (sockaddr*)&receiver, sizeof(receiver));

    cout << "UDP Message Sent!" << endl;

    closesocket(udp);
    WSACleanup();

    return 0;
}
