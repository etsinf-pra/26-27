/*
    Acortador de url usando una tabla hash
*/

#include "hash.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    HashTable urlShortener;
    string alphanum = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    // Carga las URL del fichero
    freopen("url.txt", "r", stdin);
    string originalUrl;
    vector<string> shorts;
    while (getline(cin, originalUrl)) {
        string shortUrl = "";
        for (int i = 0; i < 7; ++i) 
            shortUrl += alphanum[rand() % alphanum.size()];
        // Inserta la URL original y su versión acortada en la tabla hash
        urlShortener.insert(shortUrl, originalUrl);
        shorts.push_back(shortUrl);
        cout << "Original: " << originalUrl << " -> Shortened: " << shortUrl << endl;
    }

    // busca 5 direciones al azar
    for (int i = 0; i < 5; ++i) {
        int randomIndex = rand() % shorts.size();
        string url = urlShortener.search(shorts[randomIndex]);
        cout << "Searching for: " << shorts[randomIndex] << " -> Original URL: " << url << endl;
    }   
    return 0;
}