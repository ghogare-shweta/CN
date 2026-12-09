
#include <iostream>
#include <winsock2.h>
#include <cstring>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame {
    int seq;
    char data[100];
};

int receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

int sendAll(SOCKET s, const char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);

        if (n <= 0)
            return 0;

        total += n;
    }

    return 1;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Receiver waiting..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    Frame frame;
    int expected = 0;

    for (int i = 0; i < 3; i++) {

        if (!receiveAll(client, (char*)&frame, sizeof(frame)))
            break;

        cout << "\nReceived frame: " << frame.seq;
        cout << "\nMessage: " << frame.data << endl;

        int ack;

        if (frame.seq == expected) {
            cout << "Frame accepted!" << endl;

            ack = (frame.seq + 1) % 2;
            expected = ack;
        }
        else {
            cout << "Duplicate frame received!" << endl;
            ack = expected;
        }

        cout << "Sending ACK: " << ack << endl;

        if (!sendAll(client, (char*)&ack, sizeof(ack)))
            break;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
