/*
problema 2
Dado un vector de enteros, escribe el pseudocódigo 
de una función que calcule la mayor suma que se puede 
obtener sumando elementos consecutivos del vector. 
Por ejemplo, con $V=\{-1, 3, -2, 5, 3, -5, 2, 2\}$ 
la mayor suma es $3+(-2)+5+3 = 9$. 
Utiliza una estrategia de divide y vencerás recursiva. 
Se recomienda implementar la función de mezcla en una función separada.
*/

#include <iostream>
#include <vector>
using namespace std;

int maxCruzado(const vector<int>& v, int ini, int m, int fin){
    int sumaIzq = INT_MIN;
    int suma = 0;
    for(int i = m; i >= ini; i--){
        suma += v[i];
        if(suma > sumaIzq) 
            sumaIzq = suma;
    }
    int sumaDer = INT_MIN;
    suma = 0;
    for(int i = m + 1; i <= fin; i++){
        suma += v[i];
        if(suma > sumaDer) 
            sumaDer = suma;
    }
    return sumaIzq + sumaDer;
}

int maxSubarray(const vector<int>& v, int ini, int fin){
    if(ini == fin) 
    return v[ini];
    int m = (ini + fin) / 2;
    int maxIzq = maxSubarray(v, ini, m);
    int maxDer = maxSubarray(v, m + 1, fin);
    int maxCruz = maxCruzado(v, ini, m, fin);
    return max(maxIzq, max(maxDer, maxCruz));
}

int main() {
    vector<int> v = {-1, 3, -2, 5, 3, -5, 2, 2};
    int maxSuma = maxSubarray(v, 0, v.size() - 1);
    cout << "max suma: " << maxSuma << endl;
    return 0;
}