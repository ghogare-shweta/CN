
#include <iostream>
#include <winsock2.h>
#include <cmath>

using namespace std;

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
        cout << "Connection failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    int type, choice;
    double a, b, result;

    while (true) {

        if (!receiveAll(client, (char*)&type, sizeof(type)))
            break;

        if (type == 3)
            break;

        if (type != 1 && type != 2)
            break;

        while (true) {

            if (!receiveAll(client, (char*)&choice, sizeof(choice)))
                goto end;

            if (type == 1) {

                if (!receiveAll(client, (char*)&a, sizeof(a)) ||
                    !receiveAll(client, (char*)&b, sizeof(b)))
                    goto end;

                switch (choice) {
                    case 1: result = a + b; break;
                    case 2: result = a - b; break;
                    case 3: result = a * b; break;

                    case 4:
                        if (b == 0) {
                            result = 0;
                            cout << "Division by zero!" << endl;
                        }
                        else {
                            result = a / b;
                        }
                        break;

                    default:
                        result = 0;
                }
            }

            else {

                if (!receiveAll(client, (char*)&a, sizeof(a)))
                    goto end;

                double radians = a * 3.14159265 / 180.0;

                switch (choice) {
                    case 1: result = sin(radians); break;
                    case 2: result = cos(radians); break;
                    case 3: result = tan(radians); break;

                    default:
                        result = 0;
                }
            }

            if (!sendAll(client, (char*)&result, sizeof(result)))
                goto end;

            cout << "Result sent: " << result << endl;
        }
    }

end:

    cout << "Client disconnected!" << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
