#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

// tipos de datos para los tableros
enum Color { ROJO, AZUL, VERDE, AMARILLO, ROSA, BLANCO };
struct Celda { int num; Color color; 
// dos celdas son "iguales" si coincide unmo de los valores
inline bool operator==(const Celda& other) const {
        return num == other.num || color == other.color;
    }
};

// tableros 3x3 intercambiables
const Celda piezaA[3][3] = {
    {{5, ROSA},   {2, ROSA},  {3, ROSA}  },
    {{6, ROJO},   {4, ROJO},   {3, AMARILLO}},
    {{4, AZUL},   {5, VERDE},   {3, VERDE}}
};
const Celda piezaB[3][3] = {
    {{2, AMARILLO},   {1, BLANCO},  {1, AZUL}  },
    {{2, BLANCO},   {2, VERDE},   {2, ROJO}},
    {{4, ROSA},   {6, VERDE},   {4, BLANCO}}
};
const Celda piezaC[3][3] = {
    {{5, BLANCO},   {4, VERDE},  {3, AZUL}  },
    {{3, BLANCO},   {4, AMARILLO},   {3, ROJO}},
    {{2, AZUL},   {6, AZUL},   {6, BLANCO}}
};
const Celda piezaD[3][3] = {
    {{6, ROSA},   {5, AMARILLO},  {1, ROSA}  },
    {{1, ROJO},   {5, AZUL},   {6, AMARILLO}},
    {{1, VERDE},   {5, ROJO},   {1, AMARILLO}}
};


void copiarBloque(Celda destino[6][6], const Celda origen[3][3], int filaBase, int colBase) {
    for (int f = 0; f < 3; ++f) {
        std::copy(std::begin(origen[f]), std::end(origen[f]),
                  std::begin(destino[filaBase + f]) + colBase);
    }
}

void imprimirTablero(const Celda tablero[6][6]) {
    for (int f = 0; f < 6; ++f) {
        for (int c = 0; c < 6; ++c) {
            cout << "(" << tablero[f][c].num << ", " << tablero[f][c].color << ") ";
        }
        cout << endl;
    }
}   

bool bfs(Celda tablero[][6], vector<int>& prev) {
    queue<int> cola; // lista de nodos vivos
    bool visitado[6][6] = {false}; //noso visitados (evita bucles)
    
    cola.push(0);
    visitado[0][0] = true;
    
    while (!cola.empty()) {
        int cur = cola.front();
        cola.pop();
        int r = cur / 6;
        int c = cur % 6;
        
        // Imprimir la celda actual
        // std::cout << "-> (" << tablero[r][c].num << ", " << tablero[r][c].color << ")" << std::endl;
        
        // Lambda para explorar y verificar si es la meta
        // Se utiliza una lambda para evitar repetir código al explorar filas y columnas
        //
        auto explorar = [&](int nr, int nc) {
            if (tablero[nr][nc] == tablero[r][c] && !visitado[nr][nc]) {
                cola.push(nr * 6 + nc);
                visitado[nr][nc] = true; // marcar como visitado
                prev[nr * 6 + nc] = cur; // guardo el padre
                return (nr == 5 && nc == 5); // si es la meta devuelve true
            }
            return false;
        };
        
        // Explorar vecinos (misma fila y columna)
        for (int i = 0; i < 6; ++i) {
            if (i != c && explorar(r, i)) return true;  // misma fila
            if (i != r && explorar(i, c)) return true;  // misma columna
        }
    }
    return false;
}

void reconstructPath(Celda tablero[][6], const vector<int>& prev) {
    vector<int> path;
    // recorre los predecesores desde la meta hasta el inicio
    for (int at = 35; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    // invierte el camino para que vaya del inicio a la meta
    std::reverse(path.begin(), path.end());
    // muestra el caminmo reconstruido
    std::cout << "Camino: ";
    for (int pos : path) {
        int r = pos / 6;
        int c = pos % 6;
        std::cout << "(" << tablero[r][c].num << ", " << tablero[r][c].color << ") ";
    }
    std::cout << std::endl;
}

int main() {
    Celda tablero[6][6];

    copiarBloque(tablero, piezaA, 0, 0);
    copiarBloque(tablero, piezaB, 0, 3);
    copiarBloque(tablero, piezaC, 3, 0);
    copiarBloque(tablero, piezaD, 3, 3);

    imprimirTablero(tablero);
    std::vector<int> prev(36, -1); // para reconstruir el camino
    bool encontrado = bfs(tablero, prev);
    if(encontrado) {
        reconstructPath(tablero, prev);
    } else {
        std::cout << "No se encontró un camino." << std::endl;
    }

    return 0;
}