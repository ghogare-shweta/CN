#include <iostream>
#include <winsock2.h>

using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to calculator server!" << endl;

    int type, choice;
    double a, b, result;

    while(true){
        cout<< "\n----TCP Calculation----\n";
        cout<< "1.Arithmetic Calculator\n";
        cout<< "2.Trigonometry calculator\n";
        cout<< "3.exit\n";
        cout<< "ENter choice: ";
        cin>>type;

        send(client, (char*)&type, sizeof(type), 0);

        if(type==3)
            break;

        if(type!=1 && type!=2){
            cout<<"Invalid choice!" <<endl;
            closesocket(client);
            WSACleanup();
            return 1;
        }

        if(type==1){
            while(true){
                cout << "\n----- ARITHMETIC CALCULATOR -----\n";
                cout << "1. Addition\n";
                cout << "2. Subtraction\n";
                cout << "3. Multiplication\n";
                cout << "4. Division\n";
                cout << "5. Back to Main Menu\n";

                cout << "Enter operation: ";
                cin >> choice;

                if (choice == 5)
                    break;

                if (choice < 1 || choice > 4) {
                    cout << "Invalid choice!" << endl;
                    continue;
                }

                cout << "Enter first number: ";
                cin >> a;

                cout << "Enter second number: ";
                cin >> b;

                send(client, (char*)&choice, sizeof(choice), 0);
                send(client, (char*)&a, sizeof(a), 0);
                send(client, (char*)&b, sizeof(b), 0);

                if(recv(client, (char*)&result, sizeof(result), 0)<=0)
                    break;

                cout<< "Result: "<<result <<endl;

            }

        }
        else if(type ==2){
            while(true){
                cout << "\n----- TRIGONOMETRY CALCULATOR -----\n";
                cout << "1. Sine\n";
                cout << "2. Cosine\n";
                cout << "3. Tangent\n";
                cout << "4. Back to Main Menu\n";

                cout << "Enter operation: ";
                cin >> choice;

                if (choice == 4)
                    break;

                if (choice < 1 || choice > 3) {
                    cout << "Invalid choice!" << endl;
                    continue;
                }
                cout << "Enter angle in degrees: ";
                cin >> a;

                send(client, (char*)&choice, sizeof(choice), 0);
                send(client, (char*)&a, sizeof(a), 0);

                if (recv(client, (char*)&result, sizeof(result), 0) <= 0)
                    break;

                cout << "Result: " << result << endl;
            }
        }
        else {
            cout << "Invalid main menu choice!" << endl;
        }
    }
    closesocket(client);
    WSACleanup();

    cout << "Calculator closed!" << endl;

    return 0;

}
