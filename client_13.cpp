#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (true) {
        cout << "\n1. Script File";
        cout << "\n2. Text File";
        cout << "\n3. Audio File";
        cout << "\n4. Video File";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";

        int type;
        cin >> type;

        if (type < 1 || type > 5) {
            cout << "Invalid choice!" << endl;
            continue;
        }

        if (type == 5) {
            sendto(client, (char*)&type, sizeof(type), 0,
                   (sockaddr*)&addr, sizeof(addr));
            break;
        }

        string filename;

        if (type == 1) filename = "script.cpp";
        else if (type == 2) filename = "text.txt";
        else if (type == 3) filename = "audio.mp3";
        else filename = "video.mp4";

        ifstream file(filename, ios::binary | ios::ate);

        if (!file) {
            cout << "File not found!" << endl;
            continue;
        }

        long long fileSize = file.tellg();
        file.seekg(0, ios::beg);

        sendto(client, (char*)&type, sizeof(type), 0,
               (sockaddr*)&addr, sizeof(addr));

        sendto(client, (char*)&fileSize, sizeof(fileSize), 0,
               (sockaddr*)&addr, sizeof(addr));

        char buffer[1024];

        while (file.read(buffer, sizeof(buffer)) ||
               file.gcount() > 0) {

            int n = file.gcount();

            sendto(client, buffer, n, 0,
                   (sockaddr*)&addr, sizeof(addr));
        }

        file.close();

        cout << "File sent!" << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
