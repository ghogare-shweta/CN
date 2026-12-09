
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

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&server, sizeof(server)) == 0) {

        cout << "Connected to peer!" << endl;

        thread t1(receiveMessages, client);
        thread t2(sendMessages, client);

        t2.join();

        shutdown(client, SD_BOTH);
        running = false;

        t1.join();

    } else {
        cout << "Connection failed!" << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
