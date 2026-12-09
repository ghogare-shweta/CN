#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;
#pragma comment(lib, "ws2_32.lib")

struct Frame{
    int seq;
    char data[100];
};

int receiveAll(SOCKET s, char* data, int size){
    int total = 0;
    while(total <size){
        int n = recv(s, data+total, size-total, 0); // receive frame from sender
        if(n<=0) return 0;
        total += n;
    }
    return 1;
}
int sendAll(SOCKET s, char* data, int size){
    int total = 0;
    while(total < size){
        int n = send(s, data + total, size-total, 0); // sends ack to sender
        if(n<=0) return 0;
        total += n;
    }
    return 1;
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{}; // server address

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr)); // bind socket to address
    listen(server, 1);// wait socket for incoming connections request

    cout<< "receiver waiting.."<<endl;

    SOCKET client = accept(server, NULL, NULL); // accept connection from client

    int expected = 0;
    int receiveCount = 0;
    bool lost = false;

    while(receiveCount <6){
        Frame frame{};

        if(!receiveAll(client, (char*)&frame, sizeof(frame)))
            break;

        cout<< "\nReceived frame: "<<frame.seq;
        if(frame.seq==2 && !lost){
            cout<< "\nFrame 2 lost!"<<endl;
            lost = true;
        }
        else if(frame.seq==expected){
            cout<< "\nFrame accepted: "<<frame.data <<endl;
            expected ++;
            receiveCount++;
        }
        else{
            cout<< "\nOut of order frame rejected"<<endl;
        }

        cout<< "Sending ack: "<<expected <<endl;

        if(!sendAll(client, (char*)&expected, sizeof(expected)))
            break;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;

}
