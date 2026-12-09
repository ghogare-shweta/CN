#include <iostream>
#include <winsock2.h>
#include <string>
#include <cstring>

using namespace std;
#pragma comment(lib, "ws2_32.lib")

struct Frame{
    int seq;
    char data[100];
};

int sendAll(SOCKET s, const char* data, int size){
    int total = 0;
    while(total <size){
        int n = send(s, data + total, size-total, 0);

        if(n<=0) return 0;
        total+=n;
    }
    return 1;
}

int receiveAll(SOCKET s, char* data, int size){
    int total = 0;
    while(total <size){
        int n = recv(s, data + total, size-total, 0);
        if(n<=0) return 0;
        total += n;
    }
    return 1;
}
int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");


    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Connection failed";
        closesocket(client);
        WSACleanup();
        return 1;
    }
    char messages[3][100] = {
        "Hello",
        "How are you?",
        "Goodbye"
    };

    int seq = 0;
    int ack;

    for(int i =0; i<3; i++){
        Frame frame{};

        frame.seq = seq;
        strcpy(frame.data, messages[i]);

        cout<< "\nSending frame: "<<seq;
        cout<< "\nMessage: "<< frame.data <<endl;

        if(!sendAll(client, (char*)&frame, sizeof(frame)))
            break;

        if(!receiveAll(client, (char*)&ack, sizeof(ack)))
            break;

        cout<< "received Ack: "<<ack <<endl;

        if(ack == (seq+1)%2)
            seq = ack;

    }

    closesocket(client);
    WSACleanup();

    return 0;
}
