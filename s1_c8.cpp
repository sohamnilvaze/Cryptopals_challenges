#include<iostream>
#include<fstream>
#include<string>
#include<algorithm>
#include<map>

using namespace std;


string hexchartobinary(char c)
{
    switch(toupper(c))
    {
        case '0': return "0000";
        case '1': return "0001";
        case '2': return "0010";
        case '3': return "0011";
        case '4': return "0100";
        case '5': return "0101";
        case '6': return "0110";
        case '7': return "0111";
        case '8': return "1000";
        case '9': return "1001";
        case 'A': return "1010";
        case 'B': return "1011";
        case 'C': return "1100";
        case 'D': return "1101";
        case 'E': return "1110";
        case 'F': return "1111";
        default : return "";

    }

    return "";
}


string hextobin(string str)
{
    string binstr = "";
    for(char c : str)
    {
        binstr = binstr + hexchartobinary(c);
    }

    return binstr;
}


vector<string> split_into_blocks(string inputstr)
{
    vector<string> blocks;
    for(int i = 0; i< inputstr.length(); i = i + 128)
    {
        string reqstr = inputstr.substr(i,128);
        blocks.push_back(reqstr);
    }

    return blocks;
}


void analyse_string(string inputstr, int splitSize, int serialNo)
{
    vector<string> blocks = split_into_blocks(inputstr);

    map<string,int> mp;

    for(string block:blocks)
    {
        for(int i=0; i<128; i=i+splitSize)
        {
            string temp = block.substr(i,splitSize);
            mp[temp] = mp[temp]+1;
        }
    }
    if(mp.size() < 10)
    {
        cout<<"size of the map: " << mp.size() << "\n";
        cout<< "For serial number: "<< serialNo << "\n";
        for(const auto& pair : mp)
        {
            cout << pair.first << " : " << pair.second << "\n";
        }
    }
    cout << "\n";
}


int main()
{
    ifstream file("s1c8_input.txt");

    if(!file.is_open())
    {
        cout << "Failed to open the file";
        return 1;
    }

    vector<string> ciphertexts;
    char ch;
    string inp = "";
    while(file.get(ch))
    {
        if(ch != '\n')
        {
            inp = inp + ch;
        }
        else{
            if(inp.size() != 0)
            {
                ciphertexts.push_back(inp);
            }
            inp = "";
        }
    }
    cout << ciphertexts[0].size()<<"\n";
    vector<string> binciphertexts;
    for(string str:ciphertexts)
    {
        binciphertexts.push_back(hextobin(str));
    }
    int i=0;
    for(string str:binciphertexts)
    {
        analyse_string(str,128,i);
        i++;
    }



    return 0;


}