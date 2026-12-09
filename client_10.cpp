
#include <iostream>
#include <fstream>
#include <winsock2.h>

using namespace std;

int sendAll(SOCKET s, const char* data, int size) {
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
        cout << "Connection failed" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server" << endl;

    // Part A: Say Hello
    char msg[100] = "Hello server";

    if (!sendAll(client, msg, sizeof(msg))) {
        cout << "Failed to send message!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    char reply[100] = {0};

    if (!receiveAll(client, reply, sizeof(reply))) {
        cout << "Failed to receive reply" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Server says: " << reply << endl;

    // Part B: File Transfer
    ifstream file("sample.txt", ios::binary | ios::ate);

    if (!file) {
        cout << "File not found" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    long fileSize = file.tellg();
    file.seekg(0, ios::beg);

    if (!sendAll(client, (const char*)&fileSize, sizeof(fileSize))) {
        cout << "Failed to send file size!" << endl;
        file.close();
        closesocket(client);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    bool success = true;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        if (!sendAll(client, buffer, (int)file.gcount())) {
            success = false;
            break;
        }
    }

    file.close();

    if (success)
        cout << "File sent successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    closesocket(client);
    WSACleanup();

    return success ? 0 : 1;
}
