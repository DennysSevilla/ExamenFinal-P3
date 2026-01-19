#define FUNCIONES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIAS_HIST 30
#define MIN_ZONAS 5
#define MAX_ZONAS 20

typedef struct {
    float pm25_bueno;
    float pm25_moderado;
    float pm25_elevado;
    float co2_limite;
} Umbrales;

typedef struct {
    int id;
    char nombre[50];
    float co2_actual;
    float pm25_actual;
    float temperatura;
    float viento_kmh;
    float humedad;
    float historial_pm25[DIAS_HIST]; 
    float prediccion_pm25;
    int validado;
} Zona;

typedef struct {
    float promedio;
    float maximo;
    float minimo;
    float tendencia;
} Estadisticas;

void inicializarZonas(Zona *zonas, int num_zonas);
void ingresarDatosActuales(Zona *zonas, int num_zonas, Umbrales *umbrales);
void realizarPrediccion(Zona *z);
char* obtenerCategoria(float valor, Umbrales *umbrales);
Estadisticas calcularEstadisticas(Zona *zona);
void mostrarTendencia(float promedio, float actual);
void generarRecomendaciones(Zona *zona, FILE *archivo, Umbrales *umbrales);
void analizarDiagnostico(Zona *zona, FILE *archivo, Umbrales *umbrales);
void generarReporte(Zona *zonas, int num_zonas, Umbrales *umbrales);
void mostrarComparativa(Zona *zonas, int num_zonas, Umbrales *umbrales);
void mostrarEstadisticas(Zona *zonas, int num_zonas);
void configurarUmbrales(Umbrales *umbrales);
void guardarPersistencia(Zona *zonas, int num_zonas);
void cargarPersistencia(Zona **zonas, int *num_zonas);
float validarFloatPositivo(const char *mensaje, float minimo, float maximo);
int validarOpcion(int minimo, int maximo);
int validarNumZonas();
void limpiarBuffer();
void ingresarNombresZonas(Zona *zonas, int num_zonas);

