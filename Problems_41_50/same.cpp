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
}; 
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
void print_client_record(stclient client){
    cout << "| " << left << setw(15) << client.account_number;
    cout << "| " << left << setw(10) << client.pin_code;
    cout << "| " << left << setw(30) << client.name;
    cout << "| " << left << setw(12) << client.phone;
    cout << "| " << left << setw(12) << client.account_balance;
}
void print_all_client_data(vector <stclient> vclients){
    cout << "\n\t\t\t\t\t Client List (" << vclients.size() << ")  Client(s).";
    cout << "\n---------------------------------------------------------"; 
    cout << "-------------------------------------------\n" << endl; 
    cout << "| " << left << setw(15) << "Account Number"; 
    cout << "| " << left << setw(10) << "Pin Code "; 
    cout << "| " << left << setw(30) << "Client Name"; 
    cout << "| " << left << setw(12) << "Phone "; 
    cout << "| " << left << setw(12) << "Balance "; 
    cout << "\n---------------------------------------------------------"; 
    cout << "-------------------------------------------\n" << endl; 
    for (stclient client : vclients){
        print_client_record(client);
        cout << endl;
    }
    cout << "\n---------------------------------------------------------"; 
    cout << "-------------------------------------------\n" << endl; 
}
int main(){
    vector <stclient> vclient = load_clients_data_from_file(file_name);
    print_all_client_data(vclient);
    return 0; 
}