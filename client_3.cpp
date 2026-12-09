
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string encode(int value) {
    string code(12, '0');

    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    for (int i = 0; i < 8; i++) {
        code[pos[i] - 1] = ((value >> (7 - i)) & 1) + '0';
    }

    int parity[] = {1, 2, 4, 8};

    for (int p : parity) {
        int bit = 0;

        for (int i = 1; i <= 12; i++) {
            if (i & p)
                bit ^= (code[i - 1] - '0');
        }

        code[p - 1] = bit + '0';
    }

    return code;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(7070);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&server, sizeof(server)) != 0) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    string msg, encoded;

    cout << "Enter message: ";
    getline(cin, msg);

    for (char ch : msg)
        encoded += encode((unsigned char)ch);

    cout << "Encoded data: " << encoded << endl;

    // Introduce one bit error for demonstration
    if (encoded.length() >= 6) {
        encoded[5] = (encoded[5] == '0') ? '1' : '0';
        cout << "One bit error introduced!" << endl;
    }

    encoded += '\n';

    send(client, encoded.c_str(), encoded.length(), 0);

    cout << "Data sent successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
