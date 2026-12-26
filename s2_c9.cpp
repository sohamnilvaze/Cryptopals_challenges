#include<iostream>
#include<string>
#include<algorithm>
#include<iomanip>
#include<sstream>

using namespace std;

string dec_to_bin(const int ascii_value)
{
    int temp = ascii_value;
    string res = "";
    while(temp > 0)
    {
        if (temp % 2 == 0)
        {
            res = res + '0';
        }
        else
        {
            res = res + '1';
        }
        temp = temp / 2;
    }

    while ( res.length() < 8)
    {
        res = res + '0';
    }

    reverse(res.begin(),res.end());

    return res;

}

vector<string> process_to_bytes(string input_string)
{
    vector<string> bytes;

    for(char c : input_string)
    {
        int ascii_value = static_cast<int>(c);
        string byte_value = dec_to_bin(ascii_value);
        bytes.push_back(byte_value);
    }

    return bytes;
}

vector<string> pkcshash7_padding(string input_txt, int padding_bytes_no)
{
    stringstream ss;
    ss << hex << setw(2) << setfill('0') << padding_bytes_no;
    string res = ss.str();
    vector<string> output;
    output.push_back(input_txt);
    for(int i = 0; i<padding_bytes_no;i++)
    {
        output.push_back(res);
    }
    return output;

}

int main()
{
    int block_size = 20;
    string input_txt = "YELLOW SUBMARINE";

    vector<string> input_bytes = process_to_bytes(input_txt);

    int no_of_input_bytes = input_bytes.size();

    if(no_of_input_bytes % block_size == 0)
    {
        cout << "No need of padding as " << no_of_input_bytes << " is multiple of " << block_size << "\n";
        return 0;
    }

    int padding_bytes = block_size - (no_of_input_bytes % block_size);
    cout << "Need of padding bytes: " << padding_bytes << "\n";

    vector<string> output = pkcshash7_padding(input_txt,padding_bytes);
    cout<<"Padded string: ";
    for(string s : output)
    {
        cout<<s;
    }
    cout<<"\n";

    return 0;


}