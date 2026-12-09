#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "Server waiting..." << endl;

    char buffer[1024];
    int len = sizeof(client);

    while (true) {
        int type;

        int n = recvfrom(s, (char*)&type, sizeof(type), 0,
                         (sockaddr*)&client, &len);

        if (n != sizeof(type))
            continue;

        if (type == 5)
            break;

        string filename;

        if (type == 1) filename = "received_script.cpp";
        else if (type == 2) filename = "received_text.txt";
        else if (type == 3) filename = "received_audio.mp3";
        else if (type == 4) filename = "received_video.mp4";
        else continue;

        long long size;

        n = recvfrom(s, (char*)&size, sizeof(size), 0,
                     (sockaddr*)&client, &len);

        if (n != sizeof(size) || size < 0)
            continue;

        ofstream file(filename, ios::binary);

        if (!file.is_open())
            continue;

        while (size > 0) {
            n = recvfrom(s, buffer, sizeof(buffer), 0,
                         (sockaddr*)&client, &len);

            if (n == SOCKET_ERROR || n == 0)
                break;

            file.write(buffer, n);
            size -= n;
        }

        file.close();

        if (size == 0)
            cout << filename << " received!" << endl;
        else
            cout << "File transfer incomplete!" << endl;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
