
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool running = true;
SOCKET sock;
sockaddr_in peer;
int peerSize = sizeof(peer);

void receiveMessages() {
    char buffer[1024];

    while (running) {
        int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&peer, &peerSize);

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
               (sockaddr*)&peer, peerSize);
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9090);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&addr, sizeof(addr));

    cout << "UDP Server waiting..." << endl;

    // Wait for the first message to learn the peer address
    char buffer[1024];
    int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                     (sockaddr*)&peer, &peerSize);

    if (n > 0) {
        buffer[n] = '\0';
        cout << "Peer connected!" << endl;
        cout << "Peer: " << buffer << endl;
    }

    thread t1(receiveMessages);
    thread t2(sendMessages);

    t2.join();

    running = false;
    closesocket(sock);

    t1.detach();
    WSACleanup();

    return 0;
}
