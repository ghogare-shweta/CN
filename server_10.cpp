
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <algorithm>

using namespace std;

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

    cout << "Server waiting..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    if (client == INVALID_SOCKET) {
        cout << "Connection failed" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Part A: Receive Hello message

    char msg[100] = {0};

    if (!receiveAll(client, msg, sizeof(msg))) {
        cout << "Failed to receive message" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Client says: " << msg << endl;

    char reply[100] = "Hello Client";
    sendAll(client, reply, sizeof(reply));

    // Part B: Receive file size

    long fileSize = 0;

    if (!receiveAll(client, (char*)&fileSize, sizeof(fileSize)) || fileSize < 0) {
        cout << "Invalid file size" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    ofstream file("received.txt", ios::binary);

    if (!file) {
        cout << "Cannot create file" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Receive file data

    char buffer[1024];
    long received = 0;

    while (received < fileSize) {

        int chunk = (int)min((long)sizeof(buffer), fileSize - received);
        //ensures that we receive at most 1024 bytes never recieve more than remaining to receive

        if (!receiveAll(client, buffer, chunk)) {
            cout << "File transfer failed" << endl;
            file.close();
            closesocket(client);
            closesocket(server);
            WSACleanup();
            return 1;
        }

        file.write(buffer, chunk);
        received += chunk;
    }

    file.close();

    cout << "File received successfully!" << endl;
    cout << "Saved as received.txt" << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
