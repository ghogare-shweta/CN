#include <iostream>
#include <string>
using namespace std;

void unipolarNRZ(string data){
    cout<< "\nUnipolarNRZ: ";
    for(char bit : data)
        cout << (bit=='1' ? "+V " : "0 ");
}

void polarNRZ(string data){
    cout<< "\nPolarNRZ: ";
    for(char bit : data)
        cout << (bit== '1' ? "+V " : "-V ");
}
void nrzInverted(string data){
    cout<< "\nNRX inverted: ";
    int level = -1;

    for(char bit: data)
        if(bit=='1')
            level = -level;
        cout<< (level == 1 ? "+V " : "-V ");

}

void bipolarAMI(string data){
    cout<< "\nBipolar AMI: ";
    int level = -1;

    for(char bit: data)
        if(bit=='1'){
            level = -level;
            cout<< (level=='1' ? "+v " : "-V ");
        }
        else{
            cout<< "0 ";
        }
}
void manchester(string data){
    cout<< "\nManchester Encoding: ";
    for(char bit:data)
        if(bit=='1'){
            cout<< "-V +V ";
        }else{
             cout<< "+V -V ";
        }
}
void diffManchester(string data){
    int level = 1;
    for(char bit: data){
        if(bit=='0')
            level = -level;
        cout<< (level == 1? "+V " : "-V ");
        level = -level;
        cout<< (level == 1? "+V ": "-V ");
    }
}

int main(){
    string data;
    cout << "Enter binary data: ";
    cin >> data;

    for(char bit : data){
        if(bit != '0' && bit != '1'){
            cout << "Invalid binary data";
            return 0;
        }
    }

}
