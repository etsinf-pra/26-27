/*
Escribe el pseudocódigo de una función que verifique 
si un vector está ordenado de forma ascendente 
usando la técnica de divide y vencerás. 
*/

#include <iostream>
#include <vector>
using namespace std;

bool ordenado(const vector<int>& v, int ini, int fin) {
    // caso base: un solo elemento o vacío
    if (ini >= fin) 
        return true; 
    int m = (ini + fin) / 2;
    return ordenado(v, ini, m) && 
           ordenado(v, m + 1, fin) && 
           v[m] <= v[m + 1]; 
}

int main() {
    vector<int> v = {1, 2, 3, 4, 5};
    vector<int> v2 = {5, 3, 1, 4, 2};
    if (ordenado(v, 0, v.size() - 1)) 
        cout << "v1 ordenado" << endl;
    else 
        cout << "v1 no ordenado" << endl;
    if (ordenado(v2, 0, v2.size() - 1)) 
        cout << "v2 ordenado" << endl;
    else 
        cout << "v2 no ordenado" << endl;
    return 0;
}