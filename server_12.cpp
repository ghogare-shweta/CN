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

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    cout << "Client connected!" << endl;

    while(true){
        int type;

        if (!receiveAll(clientSocket, (char*)&type, sizeof(type)))
            break;

        if(type == 3)
            break;

        long long fileSize;

        if (!receiveAll(clientSocket, (char*)&fileSize, sizeof(fileSize)))
            break;

        string outputFile;

        if (type == 1) {
            outputFile = "received_audio.mp3";
        } else if (type == 2) {
            outputFile = "received_video.mp4";
        } else {
            cout << "Invalid choice." << endl;
            break;
        }

        ofstream file(outputFile, ios::binary);

        if(!file)
            cout<< "cant open file"<<endl;

        char buffer[1024];
        long long received = 0;
        bool success = true;

        while(received < fileSize){
            int chunk = (int)min((long)sizeof(buffer), fileSize - received);

            if (!receiveAll(clientSocket, buffer, chunk)) {
                success = false;
                break;
            }

            file.write(buffer, chunk);
            received += chunk;
        }

        file.close();

        if (!success)
            break;

        int done = 1;
        if (!sendAll(clientSocket, (char*)&done, sizeof(done)))
            break;

        cout << "File received successfully: " << outputFile << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;

}
