
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string crc(string data, string key) {
    string temp = data;

    for (int i = 0; i < key.length() - 1; i++)
        temp += '0';

    for (int i = 0; i <= temp.length() - key.length(); i++) {
        for (int j = 0; j < key.length(); j++)
            temp[i + j] = (temp[i + j] == key[j]) ? '0' : '1';

        while (i < temp.length() && temp[i] != '1')
            i++;
    }

    return temp.substr(temp.length() - key.length() + 1);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    string msg, key = "1001";

    cout << "Enter message: ";
    getline(cin, msg);

    string data = "";

    for (char c : msg) {
        for (int i = 7; i >= 0; i--)
            data += ((c >> i) & 1) + '0';
    }

    string remainder = crc(data, key);
    string codeword = data + remainder;

    cout << "CRC remainder: " << remainder << endl;
    cout << "Transmitted data: " << codeword << endl;

    send(s, codeword.c_str(), codeword.length(), 0);

    closesocket(s);
    WSACleanup();

    return 0;
}
