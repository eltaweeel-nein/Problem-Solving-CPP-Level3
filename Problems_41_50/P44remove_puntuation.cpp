#include <iostream>
#include <string>

using namespace std;
string read_text(string msg){
    cout << msg << endl;
    getline(cin, msg);
    return msg;
}
string remove_punctuations_from_string(string text){
    string result = "";
    for(int i = 0; i < text.length(); i++){
        if(!ispunct(text[i])){
            result = result + text[i];
        }
    }
    return result;
}
int main(){
    string text = read_text("Please enter a string: ");
    cout <<  "The original string is " << text << endl;
    cout << "Punctuations removed " << endl; 
    string remove_punctuations = remove_punctuations_from_string(text);
    cout << remove_punctuations << endl;
    return 0;
}