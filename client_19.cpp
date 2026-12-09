
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool running = true;
SOCKET sock;
sockaddr_in server;

void receiveMessages() {
    char buffer[1024];

    while (running) {
        int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                         NULL, NULL);

        if (n > 0) {
            buffer[n] = '\0';
            cout << "\nPeer: " << buffer << endl;
            cout << "You: ";
        }
    }
}

void sendMessages() {
    string msg;

    while (running) {
        cout << "You: ";
        if (!getline(cin, msg))
            break;

        if (msg == "exit") {
            running = false;
            break;
        }

        sendto(sock, msg.c_str(), msg.length(), 0,
               (sockaddr*)&server, sizeof(server));
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9090);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Client started!" << endl;

    // Send first message to server
    string msg = "Hello Server";
    sendto(sock, msg.c_str(), msg.length(), 0,
           (sockaddr*)&server, sizeof(server));

    thread t1(receiveMessages);
    thread t2(sendMessages);

    t2.join();

    running = false;
    closesocket(sock);

    t1.detach();
    WSACleanup();

    return 0;
}
