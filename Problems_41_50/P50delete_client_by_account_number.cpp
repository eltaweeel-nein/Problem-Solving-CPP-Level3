#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;
const string file_name = "Record.txt";
struct stclient{
    string account_number = "";
    string pin_code = "";
    string name = "";
    string phone = "";
    int account_balance = 0;
    bool mark_for_delete = false;
}; 
string read_account_number(){
    string account_number;
    cout << "Please enter your account number: " << endl;
    getline(cin, account_number);
    return account_number;
}
vector <string> split_string(string text, string delim){
    vector <string> vstring;
    short pos = 0;
    string word;
    while((pos= text.find(delim)) != std::string::npos){
        word = text.substr(0, pos);
        if (word != " "){
            vstring.push_back(word);
        }
        text.erase(0, pos + delim.length());
    }
    if (text != " "){
        vstring.push_back(text);
    }
    return vstring;
}
stclient convert_line_to_record(string line, string delim = "#//#"){
    stclient client;
    vector <string> vclient_data;
    vclient_data = split_string(line, delim);
    client.account_number = vclient_data[0];
    client.pin_code = vclient_data[1];
    client.name = vclient_data[2];
    client.phone = vclient_data[3];
    client.account_balance = stod(vclient_data[4]);
    return client;
}

vector  <stclient> load_clients_data_from_file(string file_name){
    vector <stclient> vclient;
    fstream file;
    file.open(file_name, ios::in);
    if(file.is_open()){
        string line;
        stclient client;
        while(getline(file, line)){
            client = convert_line_to_record(line);
            vclient.push_back(client);
        }
        file.close();
    }
    return vclient;
}
bool find_client_by_account_number(string account_number, stclient& client){
    vector <stclient> vclients = load_clients_data_from_file(file_name);
    for(stclient c : vclients){
        if(c.account_number == account_number){
            client = c;
            return true;
        }
    }
    return false;
}
void print_client_record(stclient client){
    cout << "| " << left << setw(15) << client.account_number;
    cout << "| " << left << setw(10) << client.pin_code;
    cout << "| " << left << setw(30) << client.name;
    cout << "| " << left << setw(12) << client.phone;
    cout << "| " << left << setw(12) << client.account_balance;
}
bool mark_client_for_delete_by_account_number(string account_number, vector <stclient>& clients){
    for (stclient& c : clients){
        if(c.account_number == account_number){
            c.mark_for_delete = true;
            return true;
        }
    }
    return false;
}
bool delete_client_by_account_number(string account_number, vector <stclient>& clients){
    stclient client;
    char answer = 'n';
    if(find_client_by_account_number(account_number, client)){
        print_client_record(client);
        cout << "\n\nAre you sure you want to delete client? \nn/y?";
        cin >> answer;
        if(answer == 'y' || answer == 'Y'){
            mark_client_for_delete_by_account_number(account_number, clients);
        }
    }
}
int main(){
    stclient client;
    string account_number = read_account_number();
    if(find_client_by_account_number(account_number, client)){
        print_client_record(client);
    }
    else{
        cout << "\nclient with account number (" << account_number << ") is not foun" << endl;
    }
    return 0; 
}