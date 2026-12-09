
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool running = true;

void receiveMessages(SOCKET s) {
    char buffer[1024];

    while (running) {
        int n = recv(s, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0) {
            running = false;
            break;
        }

        buffer[n] = '\0';
        cout << "\nPeer: " << buffer << endl;
        cout << "You: ";
    }
}

void sendMessages(SOCKET s) {
    string msg;

    while (running) {
        cout << "You: ";
        if (!getline(cin, msg))
            break;

        if (msg == "exit") {
            running = false;
            break;
        }

        send(s, msg.c_str(), msg.length(), 0);
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Waiting for peer..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    cout << "Peer connected!" << endl;

    thread t1(receiveMessages, client);
    thread t2(sendMessages, client);

    t2.join();

    shutdown(client, SD_BOTH);
    running = false;

    t1.join();

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
