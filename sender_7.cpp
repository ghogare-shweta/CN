
#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame {
    int seq;
    char data[100];
};

int sendAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Connection failed";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    char msg[6][100] = {
        "Hello", "How are you?", "Message 3",
        "Message 4", "Message 5", "Goodbye"
    };

    bool acked[6] = {false};
    int base = 0;
    int winSize = 4;
    int totalFrames = 6;

    while (base < totalFrames) {
        int end = base + winSize;

        if (end > totalFrames)
            end = totalFrames;

        cout << "\nSending window:\n";

        // Send frames that are not acknowledged
        for (int i = base; i < end; i++) {
            if (!acked[i]) {
                Frame frame{};

                frame.seq = i;
                strcpy(frame.data, msg[i]);

                cout << "Sending frame: " << frame.seq << endl;

                if (!sendAll(client, (char*)&frame, sizeof(frame)))
                    return 1;
            }
        }

        // Receive individual ACKs
        for (int i = base; i < end; i++) {
            if (!acked[i]) {
                int ack;

                if (!receiveAll(client, (char*)&ack, sizeof(ack)))
                    return 1;

                cout << "Received ACK: " << ack << endl;

                if (ack >= base && ack < end)
                    acked[ack] = true;
            }
        }

        // Retransmit only unacknowledged frames
        for (int i = base; i < end; i++) {
            if (!acked[i]) {
                cout << "\nRetransmitting frame: " << i << endl;

                Frame frame{};
                frame.seq = i;
                strcpy(frame.data, msg[i]);

                if (!sendAll(client, (char*)&frame, sizeof(frame)))
                    return 1;

                int ack;

                if (!receiveAll(client, (char*)&ack, sizeof(ack)))
                    return 1;

                if (ack == i)
                    acked[i] = true;
            }
        }

        // Slide the window
        while (base < totalFrames && acked[base]) {
            base++;
        }

        cout << "\nNext Base: " << base << endl;
    }

    cout << "\nAll frames sent successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
