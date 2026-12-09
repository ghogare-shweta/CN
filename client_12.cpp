
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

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
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    while (true) {
        cout << "\n----- MEDIA FILE TRANSFER -----" << endl;
        cout << "1. Transfer Audio File" << endl;
        cout << "2. Transfer Video File" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        int type;
        cin >> type;

        if (type < 1 || type > 3) {
            cout << "Invalid choice!" << endl;
            continue;
        }

        if (!sendAll(client, (char*)&type, sizeof(type)))
            break;

        if (type == 3)
            break;

        string filename;

        if (type == 1)
            filename = "audio.mp3";
        else
            filename = "video.mp4";

        ifstream file(filename, ios::binary | ios::ate);

        if (!file) {
            cout << filename << " not found!" << endl;
            // The server is waiting for the file size.
            // Close the connection rather than desynchronize it.
            break;
        }

        long long fileSize = (long long)file.tellg();
        file.seekg(0, ios::beg);

        if (!sendAll(client, (char*)&fileSize, sizeof(fileSize))) {
            cout << "Connection lost!" << endl;
            file.close();
            break;
        }

        int ready;

        if (!receiveAll(client, (char*)&ready, sizeof(ready))) {
            cout << "Server connection lost!" << endl;
            file.close();
            break;
        }

        if (ready == 0) {
            cout << "Server cannot create the file!" << endl;
            file.close();
            continue;
        }

        char buffer[1024];
        long long sent = 0;
        bool success = true;

        while (sent < fileSize) {
            file.read(buffer, sizeof(buffer));
            int bytes = (int)file.gcount();

            if (bytes <= 0 || !sendAll(client, buffer, bytes)) {
                success = false;
                break;
            }

            sent += bytes;
        }

        file.close();

        if (!success) {
            cout << "File transfer failed!" << endl;
            break;
        }

        int done;

        if (!receiveAll(client, (char*)&done, sizeof(done))) {
            cout << "Server connection lost!" << endl;
            break;
        }

        cout << "File sent successfully!" << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
