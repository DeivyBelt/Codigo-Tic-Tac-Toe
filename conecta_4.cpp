#include <iostream>
using namespace std;

void imprimirTablero(char tablero[6][7]) {
    cout << endl << " 1 2 3 4 5 6 7 " << endl;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (tablero[i][j] == ' ') cout << "|.";
            else cout << "|" << tablero[i][j];
        }
        cout << "|" << endl;
    }
}

int colocarFicha(char tablero[6][7], int j, char ficha) {
    for (int i = 5; i >= 0; i--) {
        if (tablero[i][j] == ' ') {
            tablero[i][j] = ficha;
            return i; 
        }
    }
    return -1; 
}

bool hayVictoria(char tablero[6][7], int f, int c, char ficha) {
    int contador, i, j;

    contador = 0;
    for (j = 0; j < 7; j++) {
        if (tablero[f][j] == ficha) contador++;
        else contador = 0;
        if (contador == 4) return true;
    }

    contador = 0;
    for (i = 0; i < 6; i++) {
        if (tablero[i][c] == ficha) contador++;
        else contador = 0;
        if (contador == 4) return true;
    }

    i = f; j = c;
    while (i > 0 && j > 0) { i--; j--; }
    contador = 0;
    while (i < 6 && j < 7) {
        if (tablero[i][j] == ficha) contador++;
        else contador = 0;
        if (contador == 4) return true;
        i++; j++;
    }

    i = f; j = c;
    while (i < 5 && j > 0) { i++; j--; }
    contador = 0;
    while (i >= 0 && j < 7) {
        if (tablero[i][j] == ficha) contador++;
        else contador = 0;
        if (contador == 4) return true;
        i--; j++;
    }

    return false;
}

bool hayEmpate(char tablero[6][7]) {
    for (int col = 0; col < 7; col++) {
        if (tablero[0][col] == ' ') return false;
    }
    return true;
}

int main() {
    char tablero[6][7];
    int i, j;
    int jugar = 1; 

    while (jugar == 1) {
        int turno = 1;

        for (i = 0; i < 6; i++) {
            for (j = 0; j < 7; j++) {
                tablero[i][j] = ' ';
            }
        }

        int terminado = 0; 

        while (terminado == 0) {
            imprimirTablero(tablero);

            cout << "Turno del jugador ";
            if (turno == 1) cout << "X"; else cout << "O";
            cout << ". Ingrese columna (1-7)(0 = terminar juego): ";
            
        char entrada;   
        int c;
        
        cin >> entrada;

         if (entrada < '0' || entrada > '9') {
             cout << "Entrada invalida. Por favor ingrese un numero entre 1 y 7." << endl;
             continue; 
             }
    
        c = entrada - '0';
        if (c == 0) {
            cout << "Juego interrumpido." << endl;
            return 0;
        }
        
        if (c < 1 || c > 7) {
            cout << "Numero invalido. Ingrese un numero entre 1 y 7" << endl;
            continue;
        }

        c = c - 1;

        char ficha = (turno == 1 ? 'X' : 'O');
        int f = colocarFicha(tablero, c, ficha);

        if (f == -1) {
            cout << " Columna llena" << endl;
            continue;
        }
            
            if (hayVictoria(tablero, f, c, ficha)) {
                imprimirTablero(tablero);
                cout << " Gana jugador " << ficha << endl;
                terminado = 1;
                continue;
            }

            if (hayEmpate(tablero)) {
                imprimirTablero(tablero);
                cout << " Empate " << endl;
                terminado = 1;
                continue;
            }

            turno = (turno == 1 ? 2 : 1);
        }

        
        cout <<"¿Quieres jugar otra vez? (1 = si, 0 = salir): ";
        if (!(cin >> jugar)) break;
    }

    cout << "Gracias por jugar." << endl;
    return 0;
}