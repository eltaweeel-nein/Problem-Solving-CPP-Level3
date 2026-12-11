#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>

using namespace std;
const string file_name = "Record.txt";
struct stclient{
    string name;
    string pin_code;
    string account_number;
    double account_balance;
    string id;
    string country;
};

stclient read_new_client(){
    stclient client;
    string account_balance;
    cout << "Please enter your name: " << endl;
    getline(cin >> ws, client.name);
    cout << "Enter your pin code: " << endl;
    getline(cin, client.pin_code);
    cout << "Enter your id " << endl;
    getline(cin, client.id);
    cout << "Enter your account balance: " << endl; 
    getline(cin, account_balance);
    client.account_balance = stod(account_balance);
    cout << "Please enter your country: " << endl;
    getline(cin, client.country);
    cout << "Please enter your account number: " << endl;
    getline(cin, client.account_number);
    return client;
}
string convert_record_to_line(stclient client, string delim = "#//#"){
    string line = "";
    line += to_string(client.account_balance) + delim;
    line += client.name + delim;
    line += client.country + delim;
    line += client.id + delim;
    line += client.pin_code + delim;
    line += client.account_number;
    return line;
}
// i should seperate 
void add_to_file(string file_name, string line){
    fstream file;
    file.open(file_name, ios::out | ios::app);
    if(file.is_open()){
        file << line << endl;
        file.close();
    }
}
void add_new_client(){
    stclient client;
    client = read_new_client();
    string line  = convert_record_to_line(client);
    add_to_file(file_name, line);
}
void add_clients(){
    char add_more = 'Y';
    do{
        system("cls");
        cout << "Adding new client: \n\n";
        add_new_client();
        cout << "\nThe client was added: do you want to add more? y or n";
        cin >> add_more; 
    }while((toupper(add_more) == 'Y'));
}
int main(){
    add_clients();
    return 0;
}