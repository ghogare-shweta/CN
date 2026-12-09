#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Frame{
    int seq;
    char data[100];
};

int sendAll(SOCKET s, const char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = send(s, data + total, size - total, 0); // send frame to receiver
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int receiveAll(SOCKET s, char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = recv(s, data + total, size - total, 0); // receives ack from the receiver
        if (n <= 0) return 0;
        total += n;
    }
    return 1;
}

int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // receiver address

    if(connect(client, (sockaddr*)&addr, sizeof(addr))==SOCKET_ERROR){ // connect client socket with server/receiver
        cout<< "connetion failed" <<endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    char msg[6][100] = {
        "Hello", "How are you?", "Message 3",
        "Message 4", "Message 5", "Goodbye"
    };
    int base = 0;
    int totalFrames = 6;
    int winSize = 4;

    while(base < totalFrames){
        int end = base + winSize;

        if(end >totalFrames)
            end = totalFrames;

        cout<< "\nsending window:\n";

        for(int i = base; i<end; i++){
            Frame frame{};
            frame.seq = i;
            strcpy(frame.data, msg[i]);

            cout<< "Sending frame: "<<frame.seq <<endl;

            if(!sendAll(client, (char*)&frame, sizeof(frame))){
                closesocket(client);
                WSACleanup();
                return 1;
            }

        }
        for(int i = base; i<end; i++){
            int ack;
            int oldbase = base;

            if(!receiveAll(client, (char*)&ack, sizeof(ack))){
                closesocket(client);
                WSACleanup();
                return 1;
            }

            cout<< "Received ACK: "<<ack << endl;

            if(ack > base)
                base = ack;

            if(base == oldbase)
                cout<< "No progress. Retransmitting from frame: " << base << endl;
        }
        cout << "Next frame to send: " << base << endl;
    }
    cout << "\nAll frames sent successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
