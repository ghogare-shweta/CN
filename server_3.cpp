
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

char decode(string code) {
    int syndrome = 0;

    int parity[] = {1, 2, 4, 8};

    for (int p : parity) {
        int bit = 0;

        for (int i = 1; i <= 12; i++) {
            if (i & p)
                bit ^= (code[i - 1] - '0');
        }

        if (bit)
            syndrome += p;
    }

    if (syndrome > 0 && syndrome <= 12) {
        cout << "Error at position: " << syndrome << endl;

        code[syndrome - 1] =
            (code[syndrome - 1] == '0') ? '1' : '0';

        cout << "Error corrected!" << endl;
    } else {
        cout << "No error detected!" << endl;
    }

    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    int value = 0;

    for (int p : pos)
        value = value * 2 + (code[p - 1] - '0');

    return (char)value;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(7070);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Server waiting..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    string data;
    char buffer[1024];
    int n;

    while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        data.append(buffer, n);

        if (data.find('\n') != string::npos)
            break;
    }

    string message;

    for (int i = 0; i + 12 <= data.size(); i += 12) {
        string code = data.substr(i, 12);
        message += decode(code);
    }

    cout << "Received message: " << message << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
