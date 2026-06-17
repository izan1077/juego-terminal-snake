#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

// Dimensiones del mapa del juego
#define ANCHO 40
#define ALTO 20

// Variables globales del juego
int juego_terminado;
int x, y, fruta_x, fruta_y, puntuacion;
enum eDireccion { PARADO = 0, IZQUIERDA, DERECHA, ARRIBA, ABAJO };
enum eDireccion dir;
// Variables para la cola
int cola_x[100];
int cola_y[100];
int longitud_cola = 0;

void Inicializar() {
    // Configuración inicial de ncurses
    initscr();             // Inicializa la pantalla para ncurses
    clear();               // Limpia la pantalla
    noecho();              // No muestra en pantalla las teclas que pulsamos
    cbreak();              // Pasa el input directamente al programa sin esperar intro
    curs_set(0);           // Esconde el cursor de la terminal
    keypad(stdscr, TRUE);  // Activa la lectura de las flechas del teclado
    nodelay(stdscr, TRUE); // Hace que getch() sea NO BLOQUEANTE (crucial para el juego)

    juego_terminado = 0;
    dir = PARADO; // Al principio la serpiente está quieta
    x = ANCHO / 2;
    y = ALTO / 2;
    
    // Posición aleatoria para la fruta
    fruta_x = rand() % (ANCHO - 2) + 1;
    fruta_y = rand() % (ALTO - 2) + 1;
    puntuacion = 0;
    longitud_cola = 0;      // Al empezar la cola no tiene longitud
}

void Dibujar() {
    clear(); // Borramos la pantalla anterior para redibujar

    // Pintar el borde superior
    for (int i = 0; i < ANCHO + 2; i++) printw("#");
    printw("\n");

    for (int i = 0; i < ALTO; i++) {
        for (int j = 0; j < ANCHO + 2; j++) {
            if (j == 0 || j == ANCHO + 1) {
                printw("#"); // Bordes laterales
            } else if (i == y && j == x) {
                printw("O"); // Cabeza de la serpiente
            } else if (i == fruta_y && j == fruta_x) {
                printw("X"); // Fruta
            } else {
                // Comprobamos si esta posición coincide con algún segmento de la cola
                int es_cola = 0;
                for (int k = 0; k < longitud_cola; k++) {
                    if (cola_x[k] == j && cola_y[k] == i) {
                        printw("o"); // Segmento de la cola en minúscula
                        es_cola = 1;
                        break;
                    }
                }
                if (!es_cola) {
                    printw(" "); // Espacio vacío
                }
            }
        }
        printw("\n");
    }

    // Pintar el borde inferior
    for (int i = 0; i < ANCHO + 2; i++) printw("#");
    printw("\n");

    // Mostrar puntuación
    printw("Puntuacion: %d   (Pulsa 'q' para salir)\n", puntuacion);
    
    refresh(); // Comando de ncurses para volcar los cambios a la pantalla real
}

void Input() {
    int tecla = getch(); // Lee el teclado (gracias a nodelay, no se queda esperando)

    switch (tecla) {
        case KEY_LEFT:
            if (dir != DERECHA) dir = IZQUIERDA;
            break;
        case KEY_RIGHT:
            if (dir != IZQUIERDA) dir = DERECHA;
            break;
        case KEY_UP:
            if (dir != ABAJO) dir = ARRIBA;
            break;
        case KEY_DOWN:
            if (dir != ARRIBA) dir = ABAJO;
            break;
        case 'q': // Salir del juego
            juego_terminado = 1;
            break;
    }
}

void Logica() {
    // 1. Guardar la posición previa del segmento 0 de la cola
    int prev_x = cola_x[0];
    int prev_y = cola_y[0];
    int prev2_x, prev2_y;
    
    // Colocamos el primer elemento de la cola donde estaba la cabeza antes de moverse
    cola_x[0] = x;
    cola_y[0] = y;

    // Desplazamos el resto del cuerpo en cadena hacia atrás
    for (int i = 1; i < longitud_cola; i++) {
        prev2_x = cola_x[i];
        prev2_y = cola_y[i];
        cola_x[i] = prev_x;
        cola_y[i] = prev_y;
        prev_x = prev2_x;
        prev_y = prev2_y;
    }

    // 2. Mover la cabeza
    switch (dir) {
        case IZQUIERDA: x--; break;
        case DERECHA:   x++; break;
        case ARRIBA:    y--; break;
        case ABAJO:     y++; break;
        default: break;
    }

    // 3. Colisión con las paredes
    if (x <= 0 || x >= ANCHO + 1 || y < 0 || y >= ALTO) {
        juego_terminado = 1;
    }

    // 4. Colisión con su propio cuerpo (solo si ya se está moviendo)
    if (dir != PARADO) {
        for (int i = 0; i < longitud_cola; i++) {
            if (cola_x[i] == x && cola_y[i] == y) {
                juego_terminado = 1; // Te has mordido la cola
            }
        }
    }

    // 5. Comer la fruta
    if (x == fruta_x && y == fruta_y) {
        puntuacion += 10;
        longitud_cola++; // ¡La serpiente crece!
        fruta_x = rand() % (ANCHO - 2) + 1;
        fruta_y = rand() % (ALTO - 2) + 1;
    }
}

int main() {
    Inicializar();

    // El Game Loop principal
    while (!juego_terminado) {
        Dibujar();
        Input();
        Logica();
        
        // Controlar la velocidad del juego (pausa en microsegundos)
        // 100000 microsegundos = 100 milisegundos
        usleep(100000); 
    }

    // Al salir del bucle, hay que cerrar ncurses correctamente para devolver
    // la terminal a su estado original, si no se romperá la pantalla.
    endwin(); 
    
    printf("\n¡Juego Terminado! Tu puntuación final fue: %d\n\n", puntuacion);
    return 0;
}