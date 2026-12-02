/*

Dada una cadena s y un diccionario D, el siguiente algoritmo
determina si la cadena se puede segmentar a partir de las palabras que
aparecen en el diccionario:
1: function Segmentar(s, i)
2: if i = len(s) then
3:      return true
4: for k = i + 1, . . . , len(s) do
5:      if s[i..k − 1] ∈ D and Segmentar(s, k) then
6:          return true
7: return false
Por ejemplo, s = ”catsandog” D = { ”cat”, ”cats”, ”and”, ”sand”, ”dog” }
devuelve false (no se puede obtener s concatenando palabras de D), pero
sí es posible si añadimos ”og” al diccionario.
Modifica la función para que utilice llamadas con memoria siguiendo un
esquema de programación dinámica.
*/
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;    


bool segmentar(const string& s, int i, const unordered_set<string>& D, vector<int>& memo) {
    if (i == s.length()) 
        return true;
    if (memo[i] != -1) 
        return memo[i];
    for (int k = i + 1; k <= s.length(); ++k) {
        if (D.find(s.substr(i, k - i)) != D.end() && segmentar(s, k, D, memo)) {
            memo[i] = 1;
            return true;
        }
    }
    memo[i] = 0;
    return false;
}


int main() {
    string s = "catsandog";
    //unordered_set<string> D = {"cat", "cats", "and", "sand", "dog"};
    unordered_set<string> D = {"cat", "cats", "and", "sand", "dog", "og"};
    
    vector<int> memo(s.length(), -1);
    if (segmentar(s, 0, D, memo)) 
        cout << "La cadena se puede segmentar." << endl;
    else 
        cout << "La cadena no se puede segmentar." << endl;
    return 0;
}