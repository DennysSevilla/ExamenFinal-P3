#include "funciones.h"

int main() {
    Zona *zonas = NULL;
    int num_zonas = 0;
    int opcion;
    Umbrales umbrales = {25.0, 50.0, 100.0, 50.0};
    
    printf("\n--- CONFIGURACION INICIAL DEL SISTEMA ---\n");
    num_zonas = validarNumZonas();
    
    zonas = (Zona *)malloc(num_zonas * sizeof(Zona));
    if (zonas == NULL) {
        printf("ERROR: No se pudo asignar memoria para las zonas.\n");
        return 1;
    }
    
    inicializarZonas(zonas, num_zonas);
    ingresarNombresZonas(zonas, num_zonas);
    cargarPersistencia(&zonas, &num_zonas);
    
    printf("\n¿Desea configurar umbrales personalizados? (1=Si, 0=No): ");
    if (validarOpcion(0, 1) == 1) {
        configurarUmbrales(&umbrales);
    }
    
    do {
        printf("\n=== SISTEMA DE GESTION DE AIRE URBANO ===\n");
        printf("1. Ingresar Datos Actuales y Climaticos\n");
        printf("2. Ver Reporte Detallado\n");
        printf("3. Ver Comparativa entre Zonas\n");
        printf("4. Ver Estadisticas Agregadas\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        opcion = validarOpcion(1, 5);

        switch (opcion) {
            case 1:
                ingresarDatosActuales(zonas, num_zonas, &umbrales);
                break;
            case 2:
                generarReporte(zonas, num_zonas, &umbrales);
                guardarPersistencia(zonas, num_zonas); 
                break;
            case 3:
                mostrarComparativa(zonas, num_zonas, &umbrales);
                break;
            case 4:
                mostrarEstadisticas(zonas, num_zonas);
                break;
            case 5:
                printf("Saliendo y guardando datos...\n");
                guardarPersistencia(zonas, num_zonas);
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 5);
    
    free(zonas);
    return 0;
}
