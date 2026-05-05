#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <omp.h>

void media(unsigned char **matrizOriginal, unsigned char **matrizFiltrada, int altura, int anchura,int filaInicial,  int extra, int iam){

    unsigned int vector[25];
    double avg;

    //Solo el hilo 0 hara la copia de los bordes de la matriz
    if(iam == 0){
        //Asignamos a la matrizFiltrada los valores de los bordes
        for(int i=0; i < altura; i++){
            matrizFiltrada[i+2][0] = matrizOriginal[i][2];
            matrizFiltrada[i+2][1] = matrizOriginal[i][1]; //la i se mueve el 0 se queda quito
            matrizFiltrada[i+2][anchura+1] = matrizOriginal[i][anchura-3]; //-1 -2= -3
            matrizFiltrada[i+2][anchura] = matrizOriginal[i][anchura-2];
        }

        for(int i=1; i<anchura; i++){
            matrizFiltrada[0][i+2] = matrizOriginal[2][i];
            matrizFiltrada[1][i+2] = matrizOriginal[1][i];
            matrizFiltrada[altura + 1][i+2] = matrizOriginal[altura-3][i];
            matrizFiltrada[altura][i+2] = matrizOriginal[altura-2][i];
        }
    }

    #pragma omp barrier
    

    // Empezamos a recorrer la matriz
    for(int i=filaInicial+1; i < extra; i++){
        for(int j=1; j <anchura-1; j++){

            // Reinicializamos el valor de avg
            avg = 0;
            
            // Asignamos los valores de los lados al vector para hacer la media
            vector[0] = matrizOriginal[i-1][j-1];
            vector[1] = matrizOriginal[i-1][j];
            vector[2] = matrizOriginal[i-1][j+1];

            vector[3] = matrizOriginal[i][j-1];
            vector[4] = matrizOriginal[i][j];
            vector[5] = matrizOriginal[i][j+1];

            vector[6] = matrizOriginal[i+1][j-1];
            vector[7] = matrizOriginal[i+1][j];
            vector[8] = matrizOriginal[i+1][j+1];

            // Calculamos la media
            for(int k=0; k<9; k++){
                avg = avg + vector[k];
            }
            avg = avg / 9;
            
            // Asignamos el valor de la media a la matrizFiltrada
            matrizFiltrada[i][j] = avg;
        }
    }

    printf("Matriz procesada por el hilo: %d\n", iam);
}


void sobel(unsigned char **matrizOriginal, unsigned char **matrizFiltrada, int altura, int anchura, int filaInicial,  int extra, int iam){

    //Matrices sobel
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    if(iam == 0){

        //Asignamos a la matrizFiltrada los valores de los bordes
        for(int i=1; i<altura-1; i++){
            matrizFiltrada[i][0] = matrizFiltrada[i][2];
            matrizFiltrada[i][anchura-1] = matrizFiltrada[i][anchura-3];
        }

        for(int i=1; i<anchura-1; i++){
            matrizFiltrada[0][i] = matrizFiltrada[2][i];
            matrizFiltrada[altura-1][i] = matrizFiltrada[altura-3][i];
        }

        // Asignamos las puntas de la matriz
        matrizFiltrada[0][0] = matrizFiltrada[2][2];
        matrizFiltrada[0][anchura-1] =  matrizFiltrada[2][anchura-3];
        matrizFiltrada[altura-1][0] =  matrizFiltrada[altura-3][2];
        matrizFiltrada[altura-1][anchura-1] = matrizFiltrada[altura-3][anchura-3];  
    }

    printf("Yo soy el hilo %d, y hago desde la fila %d hasta la fila %d\n", iam, filaInicial, extra);

    #pragma omp barrier

    // Empezamos a recorrer la matriz
    for(int i=filaInicial+1; i<extra; i++){
        for(int j=1; j<anchura-1; j++){

            // Asignamos los valores de la matriz de 3x3
            unsigned int diagonalIzquierdaArriba = matrizFiltrada[i-1][j-1]; 
            unsigned int Arriba = matrizFiltrada[i-1][j]; 
            unsigned int diagonalDerechaArriba = matrizFiltrada[i-1][j+1]; 
            unsigned int Izquierda = matrizFiltrada[i][j-1];
            unsigned int Centro = matrizFiltrada[i][j]; 
            unsigned int Derecha = matrizFiltrada[i][j+1]; 
            unsigned int diagonalIzquierdaAbajo = matrizFiltrada[i+1][j-1];
            unsigned int Abajo = matrizFiltrada[i+1][j];  
            unsigned int diagonalDerechaAbajo = matrizFiltrada[i+1][j+1]; 

            // Calculamos los valores de Gx y Gy
            int Gx1 = (diagonalIzquierdaArriba * Gx[0][0]) + (Arriba * Gx[0][1]) + (diagonalDerechaArriba * Gx[0][2]) + (Izquierda * Gx[1][0]) + (Centro * Gx[1][1]) + (Derecha * Gx[1][2]) + (diagonalIzquierdaAbajo * Gx[2][0]) + (Abajo * Gx[2][1]) + (diagonalDerechaAbajo * Gx[2][2]);
            int Gy1 = (diagonalIzquierdaArriba * Gy[0][0]) + (Arriba * Gy[0][1]) + (diagonalDerechaArriba * Gy[0][2]) + (Izquierda * Gy[1][0]) + (Centro * Gy[1][1]) + (Derecha * Gy[1][2]) + (diagonalIzquierdaAbajo * Gy[2][0]) + (Abajo * Gy[2][1]) + (diagonalDerechaAbajo * Gy[2][2]);
            int G = sqrt((Gx1*Gx1) + (Gy1*Gy1));

            // Asignamos el valor de G a la matrizOriginal
            matrizOriginal[i-1][j-1] = G;
        }
    }

    printf("Matriz procesada por el hilo: %d\n", iam);
}

void imprimirsobel(unsigned char **matrizOriginal, int altura, int anchura){

    FILE *fichero2;

    fichero2 = fopen("sobel2.raw", "wb");

    // Escribimos la matrizOriginal en el fichero sobel2.raw
    for(int i=0; i < altura; i++){
        fwrite(matrizOriginal[i], sizeof(unsigned char), anchura, fichero2);
    }
    fclose(fichero2);

}

int main(int argc, char *argv[]){

    FILE *archivoLectura, *archivoMedia, *prueba, *archivoMediana, *archivoSobel, *archivoSalida;
    unsigned char **matrizOriginal, **matrizFiltrada;
    int aux, iam;
    double start, end;
    double cpu_time_used;


    // Guardamos las variables (comodidad)
    int altura = atoi(argv[2]);
    int anchura = atoi(argv[3]);
    int opcion = atoi(argv[4]);
    int numhilos = atoi(argv[5]);

    printf("numero de hilos: %d\n", numhilos);

    int filasPorProceso, resto, filaInicial, extra;

    // Dividimos la carga de trabajo
   /* if(opcion != 3){
        filasPorProceso = (altura-2) / numhilos;
        resto = (altura-2) % numhilos;
        filaInicial = 0;
        extra = 0; 
    } 
    else{ */
        filasPorProceso = (altura) / numhilos;
        resto = (altura) % numhilos;
        filaInicial = 0;
        extra = 0; 
    //}
    

    // Abrimos el fichero
    archivoLectura = fopen(argv[1], "rb");
    archivoSalida = fopen("salida.txt", "w");

   
    // Escribimos los datos en el fichero de salida
    fprintf(archivoSalida, "Fichero de entrada: %s\n", argv[1]);
    fprintf(archivoSalida, "De tamanyo: %d x %d\n", altura, anchura);
    fprintf(archivoSalida, "Fichero de salida: salida.txt\n");
    if(opcion == 1) fprintf(archivoSalida, "Matriz generada: mediamatriz.raw\n");
    if(opcion == 2) fprintf(archivoSalida, "Matriz generada: sobel2.raw\n");
    if(opcion == 3) fprintf(archivoSalida, "Matriz generada: histograma.raw\n");
    fprintf(archivoSalida, "La matriz ha sido generado con %d hilos\n", numhilos);

    // Reservamos memoria para la matriz
    matrizOriginal = (unsigned char **)malloc(sizeof(unsigned char *) * altura);
    for(int i=0; i < altura; i++){
        matrizOriginal[i] = (unsigned char *) malloc(sizeof(unsigned char) * anchura);
    }


    if(opcion != 3){
        // Leemos el archivo y lo guardamos en la matriz
        for(int i=0; i<altura; i++){
            fread(matrizOriginal[i], sizeof(unsigned char), anchura, archivoLectura);
        }
    }

    start = omp_get_wtime();

    // Bifurcamos el codigo para elegir un metodo de filtrar la matriz
    if(opcion == 1){

        // Reservamos memoria para la matriz filtrada, lo hacemos asi porque el sobel tiene otras medidas
        matrizFiltrada = (unsigned char **)malloc(sizeof(unsigned char *) * (altura + 4));
        for(int i=0; i < (altura + 4); i++){
            matrizFiltrada[i] = (unsigned char *) malloc(sizeof(unsigned char) * (anchura + 4));
        }

        #pragma omp parallel num_threads(numhilos) shared(filasPorProceso, resto, matrizOriginal, matrizFiltrada, anchura, altura, numhilos) private(iam,filaInicial, extra) default(none)
        {
            iam = omp_get_thread_num(); //que myrank soy
            filaInicial = filasPorProceso * iam;
            extra = (filasPorProceso * iam) + filasPorProceso+1;
            if(iam == numhilos-1) extra += resto;

            printf("Yo soy el hilo %d, y hago desde la fila %d hasta la fila %d\n", iam, filaInicial, extra);

            media(matrizOriginal, matrizFiltrada, altura, anchura, filaInicial,  extra, iam);
        }

        archivoMedia = fopen("mediamatriz.raw", "wb");

        for(int i=0; i < altura; i++){
            fwrite(matrizFiltrada[i], sizeof(unsigned char), anchura, archivoMedia);
        }

        fclose(archivoMedia);

        end = omp_get_wtime();
        cpu_time_used = end - start;

        fprintf(archivoSalida, "El tiempo de proceso es de: %f\n", cpu_time_used);

    }
    else if(opcion == 2){

        matrizFiltrada = (unsigned char **)malloc(sizeof(unsigned char *) * (altura + 2));
        for(int i=0; i < altura+2; i++){
            matrizFiltrada[i] = (unsigned char *) malloc(sizeof(unsigned char) * (anchura + 2));
        }

        //Almacenamos los valores en la matriz, pero desde la [1][1] para poder copiar la simetria 
        for(int i = 1; i < altura+1; i++){
            for(int j = 1; j < anchura+1; j++){
                fread(&matrizFiltrada[i][j], sizeof(unsigned char), 1, archivoLectura);
            }
        }

        printf("%d - %d\n", altura, anchura);

        //imprimirsobel(matrizFiltrada, altura, anchura);

        #pragma omp parallel num_threads(numhilos) shared(filasPorProceso, resto, matrizOriginal, matrizFiltrada, anchura, altura, numhilos) private(iam,filaInicial, extra) default(none)
        {
            iam = omp_get_thread_num();
            filaInicial = filasPorProceso * iam;
            extra = (filasPorProceso * iam) + filasPorProceso+1;
            if(iam == numhilos-1) extra += resto;

            printf("Yo soy el hilo %d, y hago desde la fila %d hasta la fila %d\n", iam, filaInicial, extra);

            sobel(matrizOriginal, matrizFiltrada, altura+2, anchura+2, filaInicial,  extra, iam);
        
        }

        imprimirsobel(matrizOriginal, altura, anchura);

        end = omp_get_wtime();
        cpu_time_used = end - start;

        fprintf(archivoSalida, "El tiempo de proceso es de: %f\n", cpu_time_used);

    }
    else{
        return 0;
    }

    fclose(archivoLectura);

}