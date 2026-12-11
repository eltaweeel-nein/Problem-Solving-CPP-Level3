#include <iostream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;
struct stclient{
    string account_number = ""; 
    string pin_code = "";
    string name = "";
    string phone = "";
    double account_balance = 0;
};
stclient read_new_client(){
    stclient client;
    cout << "Please enter the account number: " << endl; 
    getline(cin, client.account_number);
    cout << "Please enter the pin code: " << endl;
    getline(cin, client.pin_code);
    cout << "Please enter your name: " << endl;
    getline(cin, client.name);
    cout << "Please enter your phone: " << endl;
    getline(cin, client.phone);
    cout << "Please enter account balance: " << endl;
    cin >> client.account_balance;
    return client;
}
string convert_record_to_line(string delim, stclient client){
    string client_record = "";
    client_record += client.account_number + delim;
    client_record += client.pin_code + delim;
    client_record += client.name + delim;
    client_record += client.phone+ delim;
    client_record += to_string(client.account_balance);
    return client_record;
}
int main(){
    cout << "Please enter client data" << endl;
    stclient client;
    client = read_new_client();
    cout << "Client record for saving is " << endl;
    cout << convert_record_to_line("#//#", client);
    return 0;
}