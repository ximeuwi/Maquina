#include <stdio.h>
#include <conio.h>

#define FILAS 10
#define COLUMNAS 10

enum Estado {MENU, JUEGO, INSTRUCCIONES, SALIR};

void mostrarMapa(char mapa[FILAS][COLUMNAS]){

    printf("\n");
    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            printf("%c ", mapa[i][j]);
        }
        printf("\n");
    }
}

int main(){

    enum Estado estado = MENU;

    char mapa[FILAS][COLUMNAS] = {
        {'#','#','#','#','#','#','#','#','#','#'},
        {'#','P',' ',' ','#',' ',' ',' ',' ','#'},
        {'#',' ','#',' ','#',' ','#','#',' ','#'},
        {'#',' ','#',' ',' ',' ',' ','#',' ','#'},
        {'#',' ','#','#','#','#',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#',' ','#','#','#',' ','#'},
        {'#',' ',' ','#',' ',' ',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ','M','#'},
        {'#','#','#','#','#','#','#','#','#','#'}
    };

    int jugadorX = 1;
    int jugadorY = 1;

    int choques = 0;
    char tecla;

    while(estado != SALIR){

        switch(estado){

            case MENU:

                printf("\n=== MENU ===\n");
                printf("1. Jugar\n");
                printf("2. Instrucciones\n");
                printf("3. Salir\n");

                tecla = getch();

                if(tecla=='1')
                    estado = JUEGO;

                else if(tecla=='2')
                    estado = INSTRUCCIONES;

                else if(tecla=='3'){

                    printf("\nSeguro que quieres salir? (S/N): ");
                    char conf = getch();

                    if(conf=='s' || conf=='S')
                        estado = SALIR;
                }

                else
                    printf("\nComando no valido\n");

            break;


            case INSTRUCCIONES:

                printf("\n=== INSTRUCCIONES ===\n");
                printf("W = Arriba\n");
                printf("S = Abajo\n");
                printf("A = Izquierda\n");
                printf("D = Derecha\n");
                printf("Llega a la M para ganar\n");
                printf("\nPresiona cualquier tecla para volver al menu");

                getch();

                estado = MENU;

            break;


            case JUEGO:

                system("cls");

                mostrarMapa(mapa);

                printf("\nPOSICION: X=%d Y=%d", jugadorX, jugadorY);
                printf("\nCHOQUES: %d", choques);
                printf("\nUltima tecla: %c\n", tecla);

                tecla = getch();

                int nuevaX = jugadorX;
                int nuevaY = jugadorY;

                if(tecla=='w' || tecla=='W')
                    nuevaX--;

                else if(tecla=='s' || tecla=='S')
                    nuevaX++;

                else if(tecla=='a' || tecla=='A')
                    nuevaY--;

                else if(tecla=='d' || tecla=='D')
                    nuevaY++;

                else if(tecla=='q' || tecla=='Q'){

                    printf("\nVolver al menu? (S/N): ");
                    char conf = getch();

                    if(conf=='s' || conf=='S')
                        estado = MENU;

                    break;
                }

                else{
                    printf("\nComando no valido");
                    break;
                }


                if(mapa[nuevaX][nuevaY] == '#'){
                    choques++;
                    printf("\nChocaste con una pared!");
                }

                else{

                    if(mapa[nuevaX][nuevaY] == 'M'){
                        printf("\nGANASTE!\n");
                        estado = MENU;
                        break;
                    }

                    mapa[jugadorX][jugadorY] = ' ';

                    jugadorX = nuevaX;
                    jugadorY = nuevaY;

                    mapa[jugadorX][jugadorY] = 'P';
                }

            break;

        }
    }

    printf("\nJuego terminado\n");

    return 0;
}