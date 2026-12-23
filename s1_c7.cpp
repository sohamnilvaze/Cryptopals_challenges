#include<iostream>
#include<string>
#include<algorithm>
#include<vector>
#include<stdexcept>
#include<openssl/evp.h>
#include<openssl/err.h>
#include<fstream>

using namespace std;

vector<unsigned char> decrypt_aes_ecb(vector<unsigned char> key, string input_txt)
{
    // 1. Remove newlines/carriage returns after reading the file
    input_txt.erase(remove(input_txt.begin(), input_txt.end(), '\n'), input_txt.end());
    input_txt.erase(remove(input_txt.begin(), input_txt.end(), '\r'), input_txt.end());

    // 2. Base64 decode using OpenSSL
    vector<unsigned char> input((input_txt.size() * 3) / 4);
    int decoded_len = EVP_DecodeBlock(
        input.data(), 
        reinterpret_cast<const unsigned char*>(input_txt.data()), 
        input_txt.size()
    );

    // Adjust size if the Base64 string ended with '=' padding characters
    if (input_txt.size() >= 1 && input_txt[input_txt.size() - 1] == '=') decoded_len--;
    if (input_txt.size() >= 2 && input_txt[input_txt.size() - 2] == '=') decoded_len--;

    input.resize(decoded_len);

    
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new(); 
    if(!ctx)
    {
        throw runtime_error("Failed to create EVP_CIPHER_CTX context");
    }

    if(1 != EVP_DecryptInit_ex(ctx, EVP_aes_128_ecb(), nullptr, key.data(),nullptr))
    {
        EVP_CIPHER_CTX_free(ctx);
        throw runtime_error("EVP_DecryptInit_ex failed");
    }

    vector<unsigned char> plaintext(input.size() + EVP_MAX_BLOCK_LENGTH);
    int len = 0;
    int plaintext_len = 0;

    if(1 != EVP_DecryptUpdate(ctx, plaintext.data(), &len, input.data(), input.size()))
    {
        EVP_CIPHER_CTX_free(ctx);
        throw runtime_error("EVPDecrypt_Update failed");
    }

    plaintext_len = len;

    if( 1 != EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len))
    {
        EVP_CIPHER_CTX_free(ctx);
        throw runtime_error("EVP+DecryptFinal_ex failed due to bad padding or wrong key");
    }

    plaintext_len+=len;

    EVP_CIPHER_CTX_free(ctx);
    plaintext.resize(plaintext_len);
    return plaintext;

}


int main()
{
    string key_str = "YELLOW SUBMARINE";

    ifstream file("s1c7_input.txt");

    if ( !file.is_open())
    {
        cout << "Failed to open the file";
        return 1;
    }

    string input_txt = "";
    char ch;
    while(file.get(ch))
    {
        input_txt = input_txt + ch;
    }

    vector<unsigned char> key(key_str.begin(),key_str.end());
    

    try{
        vector<unsigned char> decrypted = decrypt_aes_ecb(key, input_txt);
        string result(decrypted.begin(), decrypted.end());
        cout<< "Result: "<< result << "\n";
    } catch (exception& e){
        cerr<< " Error: "<< e.what() << "\n";
    }

    return 0;

}


