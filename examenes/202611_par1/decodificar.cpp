/*
problema 4

Un mensaje se codifica con dígitos donde a cada letra 
de la ''A'' a la ''Z'' se le hace corresponder un número 
del ''1'' al ''26''. Escribe el pseudocódigo de un 
algoritmo que, dada una cadena de dígitos $s$, cuente 
cuántas formas distintas hay de decodificarla. 
Por ejemplo, la cadena ''12'' puede decodificarse a 
''AB'' (1 $\rightarrow$ A y 2 $\rightarrow$ B) y a ''L''
 (12 $\rightarrow$ L), así que el resultado es 2. 
Utiliza una estrategia de programación dinámica recursiva.
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int decodificar(const string& s, int i, vector<int>& memo) {
    if (memo[i] != -1) 
        return memo[i];
    // una forma de decodificar
    if (i == s.length()) {
        memo[i] = 1;
        return 1; 
    }
    // no hay decodificación válida
    if (s[i] == '0') {
        memo[i] = 0;
        return 0; 
    }

    // decodificar un dígito
    memo[i] = decodificar(s, i + 1, memo); 
    // decodificar dos dígitos (si es posible)
    if (i + 1 < s.length()){
        int num = (s[i] - '0') * 10 + (s[i + 1] - '0');
        if(num >= 10 && num <= 26) {
            memo[i] += decodificar(s, i + 2, memo); 
        }                                                                                                                                
    } 
    return memo[i];
}


string codify(const string& s) {
    string coded;
    for (char c : s) 
        // Convertir 'A' a 1, 'B' a 2, ..., 'Z' a 26
        coded += to_string(c - 'A' + 1); 
    return coded;
}


int main() {
    // 3 formas: 
    // "1 2 3" -> "ABC", 
    // "1 23" -> "AW", 
    // "12 3" -> "LC"
    string s = "123";

    // memo tiene un elemento adicional para manejar el caso base cuando i == s.length()
    // memo[n] corresponde a la cadena vacia
    // memo[0] corresponde a la cadena completa
    vector<int> memo(s.length()+1, -1);
    int result = decodificar(s, 0, memo);
    cout << "Número de formas de decodificar: " << result << endl;
    return 0;
}