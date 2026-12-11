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

// split string function >> 
vector <string> split_string(string text, string delim){
    vector <string> words;
    string word;
    int pos = 0;
    while((pos = text.find(delim)) != string::npos){
        word = text.substr(0, pos);
        if(word != ""){
            words.push_back(word);
        }
        text.erase(0, pos + delim.length());
    }
    if (text != ""){
            words.push_back(text);
    }
    return words;
}

stclient convert_line_to_record(string line, string delim){
    vector <string> words;
    stclient client;
    words = split_string(line, delim);
    client.account_number = words[0];
    client.pin_code = words[1];
    client.name = words[2];
    client.phone = words[3];
    client.account_balance = stod(words[4]);
    return client;
}
void print_client(stclient client){
    cout << "\n\nThe following is the extracted client: " << endl;
    cout << "Account Number: " << client.account_number << endl;
    cout << "Pin Code: " << client.pin_code << endl;
    cout << "Name: " << client.name << endl;
    cout << "Phone: " << client.phone << endl;
    cout << "Account Balance: " << client.account_balance << endl;
}
int main(){
    string line = "90348439#//#9348#//#Ahmed#//#943949#//#83948498349.983475";
    stclient client = convert_line_to_record(line, "#//#");
    print_client(client);
    return 0;
}