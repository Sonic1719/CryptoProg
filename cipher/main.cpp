#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/files.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>

using namespace std;
using namespace CryptoPP;

void deriveKeyFromPassword(const string& password, SecByteBlock& key) {
    byte salt[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    PKCS12_PBKDF<SHA256> pbkdf;
    pbkdf.DeriveKey(
        key, key.size(),
        0,
        (byte*)password.data(), password.size(),
        salt, sizeof(salt),
        1024, 
        0.0
    );
}

void encryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key(AES::DEFAULT_KEYLENGTH);
    deriveKeyFromPassword(password, key);

    AutoSeededRandomPool prng;
    byte iv[AES::BLOCKSIZE];
    prng.GenerateBlock(iv, sizeof(iv));

    ofstream out(outFile, ios::binary);
    if (!out) {
        cerr << "Не удалось открыть выходной файл!" << endl;
        return;
    }
    out.write((char*)iv, sizeof(iv));

    CBC_Mode<AES>::Encryption enc;
    enc.SetKeyWithIV(key, key.size(), iv);

    FileSource(inFile.c_str(), true,
        new StreamTransformationFilter(enc,
            new FileSink(out)
        )
    );

    cout << "Файл успешно зашифрован." << endl;
}

void decryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key(AES::DEFAULT_KEYLENGTH);
    deriveKeyFromPassword(password, key);

    ifstream in(inFile, ios::binary);
    if (!in) {
        cerr << "Не удалось открыть входной файл!" << endl;
        return;
    }

    byte iv[AES::BLOCKSIZE];
    in.read((char*)iv, sizeof(iv));

    CBC_Mode<AES>::Decryption dec;
    dec.SetKeyWithIV(key, key.size(), iv);

    FileSource(in, true,
        new StreamTransformationFilter(dec,
            new FileSink(outFile.c_str())
        )
    );

    cout << "Файл успешно расшифрован." << endl;
}

int main() {
    int mode;
    string inFile, outFile, password;

    cout << "Выберите режим работы:\n";
    cout << "1 - Зашифрование\n";
    cout << "2 - Расшифрование\n";
    cout << "> ";
    cin >> mode;

    if (mode != 1 && mode != 2) {
        cout << "Неверный режим!" << endl;
        return 1;
    }

    cout << "Введите имя исходного файла: ";
    cin >> inFile;
    cout << "Введите имя выходного файла: ";
    cin >> outFile;
    cout << "Введите пароль: ";
    cin >> password;

    try {
        if (mode == 1) {
            encryptFile(inFile, outFile, password);
        } else {
            decryptFile(inFile, outFile, password);
        }
    } catch (const Exception& e) {
        cerr << "Ошибка Crypto++: " << e.what() << endl;
        return 1;
    }

    return 0;
}
