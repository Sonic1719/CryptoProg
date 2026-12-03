#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
    string filename;

    if (argc > 1) {
        filename = argv[1];
    } else {
        cout << "Введите имя файла для хэширования: ";
        cin >> filename;
    }

    try {
        SHA1 hash;
        string digest;

        FileSource(filename.c_str(), true,
            new HashFilter(hash,
                new HexEncoder(
                    new StringSink(digest),
                    false 
                )
            )
        );

        cout << "SHA-1: " << digest << endl;
    } catch (const Exception& e) {
        cerr << "Ошибка при работе с файлом: " << e.what() << endl;
        return 1;
    }

    return 0;
}
