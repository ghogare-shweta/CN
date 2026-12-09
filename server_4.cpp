
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string crc(string data, string key) {
    string temp = data;

    for (int i = 0; i < key.length() - 1; i++)
        temp += '0';

    for (int i = 0; i <= temp.length() - key.length();) {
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
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Waiting for client...\n";

    SOCKET client = accept(s, NULL, NULL);

    char buffer[1024] = {0};
    int n = recv(client, buffer, sizeof(buffer) - 1, 0);

    if (n > 0) {
        string received(buffer, n);
        string key = "1001";

        string remainder = crc(received, key);

        cout << "Received data: " << received << endl;

        if (remainder == "000")
            cout << "No error detected!" << endl;
        else
            cout << "Error detected!" << endl;
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
