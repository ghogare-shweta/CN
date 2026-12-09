
#include <iostream>
#include <cstring>
#include <winsock2.h>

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
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int sendAll(SOCKET s, const char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return 0;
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

    bool received[6] = {false};
    bool lost = false;
    int count = 0;

    while (count < 6) {
        Frame frame{};

        if (!receiveAll(client, (char*)&frame, sizeof(frame)))
            break;

        cout << "\nReceived frame: " << frame.seq;

        // Check sequence number
        if (frame.seq < 0 || frame.seq >= 6) {
            cout << "\nInvalid frame!" << endl;
            continue;
        }

        // Simulate loss of frame 2 once
        if (frame.seq == 2 && !lost) {
            cout << "\nFrame 2 lost!" << endl;
            lost = true;
        }
        else {
            if (!received[frame.seq]) {
                received[frame.seq] = true;
                count++;

                cout << "\nFrame accepted and stored: "
                     << frame.data << endl;
            }
            else {
                cout << "\nDuplicate frame received!" << endl;
            }

            // Send individual ACK
            int ack = frame.seq;

            cout << "Sending ACK: " << ack << endl;

            if (!sendAll(client, (const char*)&ack, sizeof(ack)))
                break;
        }
    }

    cout << "\nAll frames received!" << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
