#include "funciones.h"

void inicializarZonas(Zona *zonas, int num_zonas) {
    for (int i = 0; i < num_zonas; i++) {
        zonas[i].id = i + 1;
        zonas[i].nombre[0] = '\0';
        zonas[i].co2_actual = 0.0;
        zonas[i].pm25_actual = 0.0;
        zonas[i].temperatura = 0.0;
        zonas[i].viento_kmh = 0.0;
        zonas[i].humedad = 0.0;
        zonas[i].prediccion_pm25 = 0.0;
        zonas[i].validado = 0;
        for(int d=0; d<DIAS_HIST; d++){
            zonas[i].historial_pm25[d] = 20.0 + (rand() % 20); 
        }
    }
}

void ingresarDatosActuales(Zona *zonas, int num_zonas, Umbrales *umbrales) {
    printf("\n--- INGRESO DE DATOS ACTUALES ---\n");
    for (int i = 0; i < num_zonas; i++) {
        printf("\nZona %d: %s\n", zonas[i].id, zonas[i].nombre);
        
        zonas[i].co2_actual = validarFloatPositivo("Nivel CO2 actual (0-500 ppm): ", 0.0, 500.0);
        zonas[i].pm25_actual = validarFloatPositivo("Nivel PM2.5 actual (0-300 ug/m3): ", 0.0, 300.0);
        zonas[i].temperatura = validarFloatPositivo("Temperatura (C) (-50 a 60): ", -50.0, 60.0);
        zonas[i].viento_kmh = validarFloatPositivo("Viento (km/h) (0-100): ", 0.0, 100.0);
        zonas[i].humedad = validarFloatPositivo("Humedad (%%) (0-100): ", 0.0, 100.0);
        
        zonas[i].validado = 1;
        
        for(int k=0; k < DIAS_HIST - 1; k++){
            zonas[i].historial_pm25[k] = zonas[i].historial_pm25[k+1];
        }
        zonas[i].historial_pm25[DIAS_HIST-1] = zonas[i].pm25_actual;
    }
    printf("\nDatos ingresados y validados exitosamente.\n");
}

void realizarPrediccion(Zona *z) {
    float suma = 0;
    float promedio_hist = 0;
    float peso_total = 0;

    for(int i=0; i<DIAS_HIST; i++){
        float peso = (i >= DIAS_HIST - 5) ? 2.0 : 1.0; 
        suma += z->historial_pm25[i] * peso;
        peso_total += peso;
    }
    promedio_hist = suma / peso_total;

    float factor_clima = 1.0;
    if (z->viento_kmh < 5.0) factor_clima += 0.15;
    else if (z->viento_kmh > 20.0) factor_clima -= 0.15;

    if (z->humedad > 80.0) factor_clima += 0.05;

    z->prediccion_pm25 = promedio_hist * factor_clima;
}

char* obtenerCategoria(float valor, Umbrales *umbrales) {
    if (valor <= umbrales->pm25_bueno) return "BUENO";
    else if (valor <= umbrales->pm25_moderado) return "MODERADO";
    else if (valor <= umbrales->pm25_elevado) return "ELEVADO";
    else return "CRITICO";
}

Estadisticas calcularEstadisticas(Zona *zona) {
    Estadisticas est;
    est.promedio = 0.0;
    est.maximo = zona->historial_pm25[0];
    est.minimo = zona->historial_pm25[0];
    est.tendencia = 0.0;
    
    for (int i = 0; i < DIAS_HIST; i++) {
        est.promedio += zona->historial_pm25[i];
        if (zona->historial_pm25[i] > est.maximo) est.maximo = zona->historial_pm25[i];
        if (zona->historial_pm25[i] < est.minimo) est.minimo = zona->historial_pm25[i];
    }
    est.promedio /= DIAS_HIST;
    
    float suma_ultimos_5 = 0, suma_primeros_5 = 0;
    for (int i = 0; i < 5; i++) {
        suma_ultimos_5 += zona->historial_pm25[DIAS_HIST - 5 + i];
        suma_primeros_5 += zona->historial_pm25[i];
    }
    est.tendencia = (suma_ultimos_5 / 5.0) - (suma_primeros_5 / 5.0);
    
    return est;
}

void mostrarTendencia(float promedio, float actual) {
    printf("      Tendencia: ");
    if (actual > promedio + 5) {
        printf("EMPEORANDO (aumentando)\n");
    } else if (actual < promedio - 5) {
        printf("MEJORANDO (disminuyendo)\n");
    } else {
        printf("ESTABLE\n");
    }
}

void generarRecomendaciones(Zona *zona, FILE *archivo, Umbrales *umbrales) {
    char *categoria = obtenerCategoria(zona->prediccion_pm25, umbrales);
    
    if (zona->validado == 0) {
        fprintf(archivo, "   [SIN DATOS] No hay datos validados para esta zona\n");
        printf("   [SIN DATOS] No hay datos validados para esta zona\n");
        return;
    }
    
    fprintf(archivo, "   Categoria: %s\n", categoria);
    printf("   Categoria: %s\n", categoria);
}

void analizarDiagnostico(Zona *zona, FILE *archivo, Umbrales *umbrales) {
    fprintf(archivo, "\n   === ANALISIS DETALLADO ===\n");
    printf("\n   === ANALISIS DETALLADO ===\n");
    
    if (zona->validado == 0) {
        fprintf(archivo, "   SIN DATOS VALIDADOS\n");
        printf("   SIN DATOS VALIDADOS\n");
        return;
    }
    
    fprintf(archivo, "   Parametros Actuales:\n");
    printf("   Parametros Actuales:\n");
    fprintf(archivo, "      - CO2 Actual: %.2f ppm", zona->co2_actual);
    printf("      - CO2 Actual: %.2f ppm", zona->co2_actual);
    if (zona->co2_actual > 50.0) {
        fprintf(archivo, " [ELEVADO]\n");
        printf(" [ELEVADO]\n");
    } else {
        fprintf(archivo, " [Normal]\n");
        printf(" [Normal]\n");
    }
    
    fprintf(archivo, "      - PM2.5 Actual: %.2f ug/m3", zona->pm25_actual);
    printf("      - PM2.5 Actual: %.2f ug/m3", zona->pm25_actual);
    if (zona->pm25_actual > 25.0) {
        fprintf(archivo, " [ELEVADO]\n");
        printf(" [ELEVADO]\n");
    } else {
        fprintf(archivo, " [Normal]\n");
        printf(" [Normal]\n");
    }
    
    fprintf(archivo, "      - Temperatura: %.2f C\n", zona->temperatura);
    printf("      - Temperatura: %.2f C\n", zona->temperatura);
    
    fprintf(archivo, "      - Velocidad del Viento: %.2f km/h", zona->viento_kmh);
    printf("      - Velocidad del Viento: %.2f km/h", zona->viento_kmh);
    if (zona->viento_kmh < 5.0) {
        fprintf(archivo, " [BAJO - Dispersión deficiente]\n");
        printf(" [BAJO - Dispersión deficiente]\n");
    } else if (zona->viento_kmh > 20.0) {
        fprintf(archivo, " [ALTO - Buena dispersión]\n");
        printf(" [ALTO - Buena dispersión]\n");
    } else {
        fprintf(archivo, " [Moderado]\n");
        printf(" [Moderado]\n");
    }
    
    fprintf(archivo, "      - Humedad: %.2f %%", zona->humedad);
    printf("      - Humedad: %.2f %%", zona->humedad);
    if (zona->humedad > 80.0) {
        fprintf(archivo, " [ALTA - Favorece contaminantes]\n");
        printf(" [ALTA - Favorece contaminantes]\n");
    } else {
        fprintf(archivo, " [Normal]\n");
        printf(" [Normal]\n");
    }
    
    fprintf(archivo, "\n   Prediccion PM2.5 (24h): %.2f ug/m3\n", zona->prediccion_pm25);
    printf("   Prediccion PM2.5 (24h): %.2f ug/m3\n", zona->prediccion_pm25);
    
    fprintf(archivo, "\n   === MOTIVOS DEL ESTADO ===\n");
    printf("\n   === MOTIVOS DEL ESTADO ===\n");
    
    if (zona->prediccion_pm25 > 100.0) {
        fprintf(archivo, "   ESTADO: CRITICO\n");
        printf("   ESTADO: CRITICO\n");
        fprintf(archivo, "   RECOMENDACIONES URGENTES:\n");
        printf("   RECOMENDACIONES URGENTES:\n");
        fprintf(archivo, "      * RESTRICCION VEHICULAR\n");
        printf("      * RESTRICCION VEHICULAR\n");
        fprintf(archivo, "      * USO OBLIGATORIO DE MASCARILLA\n");
        printf("      * USO OBLIGATORIO DE MASCARILLA\n");
    } else if (zona->prediccion_pm25 > 50.0) {
        fprintf(archivo, "   ESTADO: ELEVADO\n");
        printf("   ESTADO: ELEVADO\n");
        fprintf(archivo, "   RECOMENDACIONES:\n");
        printf("   RECOMENDACIONES:\n");
        fprintf(archivo, "      * Limitar actividades al aire libre\n");
        printf("      * Limitar actividades al aire libre\n");
        fprintf(archivo, "      * Considerar uso de mascarilla\n");
        printf("      * Considerar uso de mascarilla\n");
    } else if (zona->prediccion_pm25 > 25.0) {
        fprintf(archivo, "   ESTADO: MODERADO\n");
        printf("   ESTADO: MODERADO\n");
        fprintf(archivo, "   RECOMENDACIONES:\n");
        printf("   RECOMENDACIONES:\n");
        fprintf(archivo, "      * Monitoreo regular\n");
        printf("      * Monitoreo regular\n");
    } else {
        fprintf(archivo, "   ESTADO: BUENO\n");
        printf("   ESTADO: BUENO\n");
    }
}

void generarReporte(Zona *zonas, int num_zonas, Umbrales *umbrales) {
    FILE *archivo = fopen("reporte_contaminacion.txt", "w");
    if (archivo == NULL) {
        printf("Error al crear reporte.\n");
        return;
    }

    printf("\n--- GENERANDO REPORTE Y PREDICCIONES ---\n");
    fprintf(archivo, "========================================\n");
    fprintf(archivo, "  REPORTE DETALLADO DE GESTION DE AIRE\n");
    fprintf(archivo, "========================================\n\n");

    for (int i = 0; i < num_zonas; i++) {
        realizarPrediccion(&zonas[i]);

        fprintf(archivo, "\n[ZONA %d] %s\n", zonas[i].id, zonas[i].nombre);
        printf("\n[ZONA %d] %s\n", zonas[i].id, zonas[i].nombre);
        fprintf(archivo, "----------------------------------------\n");
        printf("----------------------------------------\n");
        
        generarRecomendaciones(&zonas[i], archivo, umbrales);
        analizarDiagnostico(&zonas[i], archivo, umbrales);
        
        fprintf(archivo, "\n========================================\n");
        printf("\n========================================\n");
    }

    fclose(archivo);
    printf("\nReporte exportado exitosamente a 'reporte_contaminacion.txt'.\n");
}

void mostrarComparativa(Zona *zonas, int num_zonas, Umbrales *umbrales) {
    printf("\n=== COMPARATIVA ENTRE ZONAS ===\n");
    
    int zonas_validas = 0;
    for (int i = 0; i < num_zonas; i++) {
        if (zonas[i].validado) zonas_validas++;
    }
    
    if (zonas_validas == 0) {
        printf("No hay datos validados. Ingrese datos primero.\n");
        return;
    }
    
    realizarPrediccion(&zonas[0]);
    int mas_contaminada = 0;
    int menos_contaminada = 0;
    float max_pm25 = zonas[0].prediccion_pm25;
    float min_pm25 = zonas[0].prediccion_pm25;
    
    for (int i = 1; i < num_zonas; i++) {
        realizarPrediccion(&zonas[i]);
        if (zonas[i].prediccion_pm25 > max_pm25) {
            max_pm25 = zonas[i].prediccion_pm25;
            mas_contaminada = i;
        }
        if (zonas[i].prediccion_pm25 < min_pm25) {
            min_pm25 = zonas[i].prediccion_pm25;
            menos_contaminada = i;
        }
    }
    
    printf("\nRanking de Zonas por Contaminacion:\n");
    printf("------------------------------------\n");
    
    Zona temp;
    for (int i = 0; i < num_zonas - 1; i++) {
        for (int j = 0; j < num_zonas - i - 1; j++) {
            if (zonas[j].prediccion_pm25 < zonas[j+1].prediccion_pm25) {
                temp = zonas[j];
                zonas[j] = zonas[j+1];
                zonas[j+1] = temp;
            }
        }
    }
    
    for (int i = 0; i < num_zonas; i++) {
        char *categoria = obtenerCategoria(zonas[i].prediccion_pm25, umbrales);
        printf("%d. %s - PM2.5: %.2f ug/m3 (%s)\n", 
               i+1, zonas[i].nombre, zonas[i].prediccion_pm25, categoria);
    }
    
    printf("\n[MAS CONTAMINADA] %s: %.2f ug/m3\n", 
           zonas[mas_contaminada].nombre, max_pm25);
    printf("[MENOS CONTAMINADA] %s: %.2f ug/m3\n", 
           zonas[menos_contaminada].nombre, min_pm25);
    printf("Diferencia: %.2f ug/m3\n\n", max_pm25 - min_pm25);
}

void mostrarEstadisticas(Zona *zonas, int num_zonas) {
    printf("\n=== ESTADISTICAS AGREGADAS ===\n");
    
    int zonas_validas = 0;
    for (int i = 0; i < num_zonas; i++) {
        if (zonas[i].validado) zonas_validas++;
    }
    
    if (zonas_validas == 0) {
        printf("No hay datos validados. Ingrese datos primero.\n");
        return;
    }
    
    printf("\nAnalisis del Historico (ultimos 30 dias):\n");
    printf("==========================================\n\n");
    
    for (int i = 0; i < num_zonas; i++) {
        if (!zonas[i].validado) continue;
        
        Estadisticas est = calcularEstadisticas(&zonas[i]);
        
        printf("Zona: %s\n", zonas[i].nombre);
        printf("   Promedio PM2.5: %.2f ug/m3\n", est.promedio);
        printf("   Maximo: %.2f ug/m3\n", est.maximo);
        printf("   Minimo: %.2f ug/m3\n", est.minimo);
        mostrarTendencia(est.promedio, zonas[i].pm25_actual);
        if (est.tendencia > 5) {
            printf("      General: EMPEORANDO (cambio: +%.2f)\n", est.tendencia);
        } else if (est.tendencia < -5) {
            printf("      General: MEJORANDO (cambio: %.2f)\n", est.tendencia);
        } else {
            printf("      General: ESTABLE\n");
        }
        printf("\n");
    }
    
    float promedio_general = 0;
    for (int i = 0; i < num_zonas; i++) {
        if (zonas[i].validado) {
            promedio_general += zonas[i].pm25_actual;
        }
    }
    promedio_general /= zonas_validas;
    printf("Promedio General de Todas las Zonas: %.2f ug/m3\n", promedio_general);
}

void configurarUmbrales(Umbrales *umbrales) {
    printf("\n=== CONFIGURACION DE UMBRALES ===\n");
    printf("Valores actuales:\n");
    printf("  PM2.5 Bueno: %.1f ug/m3\n", umbrales->pm25_bueno);
    printf("  PM2.5 Moderado: %.1f ug/m3\n", umbrales->pm25_moderado);
    printf("  PM2.5 Elevado: %.1f ug/m3\n", umbrales->pm25_elevado);
    printf("  CO2 Limite: %.1f ppm\n\n", umbrales->co2_limite);
    
    printf("1. Cambiar umbral Bueno (actualmente %.1f): ", umbrales->pm25_bueno);
    umbrales->pm25_bueno = validarFloatPositivo("", 0.0, 100.0);
    
    printf("2. Cambiar umbral Moderado (actualmente %.1f): ", umbrales->pm25_moderado);
    umbrales->pm25_moderado = validarFloatPositivo("", umbrales->pm25_bueno, 150.0);
    
    printf("3. Cambiar umbral Elevado (actualmente %.1f): ", umbrales->pm25_elevado);
    umbrales->pm25_elevado = validarFloatPositivo("", umbrales->pm25_moderado, 300.0);
    
    printf("4. Cambiar limite CO2 (actualmente %.1f): ", umbrales->co2_limite);
    umbrales->co2_limite = validarFloatPositivo("", 0.0, 500.0);
    
    printf("\nUmbrales actualizados correctamente.\n");
}

void guardarPersistencia(Zona *zonas, int num_zonas) {
    FILE *archivo = fopen("datos_historicos.dat", "wb");
    if (archivo != NULL) {
        fwrite(&num_zonas, sizeof(int), 1, archivo);
        fwrite(zonas, sizeof(Zona), num_zonas, archivo);
        fclose(archivo);
    }
}

void cargarPersistencia(Zona **zonas, int *num_zonas) {
    FILE *archivo = fopen("datos_historicos.dat", "rb");
    if (archivo != NULL) {
        int zonas_archivo;
        fread(&zonas_archivo, sizeof(int), 1, archivo);
        
        if (zonas_archivo == *num_zonas) {
            fread(*zonas, sizeof(Zona), *num_zonas, archivo);
            
            int validacion_ok = 1;
            for (int i = 0; i < *num_zonas; i++) {
                if ((*zonas)[i].pm25_actual < 0 || (*zonas)[i].pm25_actual > 300.0 ||
                    (*zonas)[i].temperatura < -50 || (*zonas)[i].temperatura > 60.0 ||
                    (*zonas)[i].humedad < 0 || (*zonas)[i].humedad > 100.0) {
                    validacion_ok = 0;
                    break;
                }
            }
            
            if (validacion_ok) {
                fclose(archivo);
                printf("Datos historicos cargados y validados correctamente.\n");
            } else {
                fclose(archivo);
                printf("Advertencia: Datos historicos contienen valores inconsistentes. Se ignoraran.\n");
            }
        } else {
            fclose(archivo);
            printf("Archivo de datos incompatible con el numero de zonas configurado.\n");
        }
    } else {
        printf("No hay datos previos. Iniciando con valores por defecto.\n");
    }
}

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

float validarFloatPositivo(const char *mensaje, float minimo, float maximo) {
    float valor;
    int resultado;
    
    while (1) {
        printf("%s", mensaje);
        resultado = scanf("%f", &valor);
        
        if (resultado != 1) {
            printf("ERROR: Debe ingresar un numero valido.\n");
            limpiarBuffer();
            continue;
        }
        
        if (valor < minimo || valor > maximo) {
            printf("ERROR: El valor debe estar entre %.1f y %.1f.\n", minimo, maximo);
            limpiarBuffer();
            continue;
        }
        
        limpiarBuffer();
        return valor;
    }
}

int validarOpcion(int minimo, int maximo) {
    int valor;
    int resultado;
    
    while (1) {
        resultado = scanf("%d", &valor);
        
        if (resultado != 1) {
            printf("ERROR: Debe ingresar un numero valido. Intente de nuevo: ");
            limpiarBuffer();
            continue;
        }
        
        if (valor < minimo || valor > maximo) {
            printf("ERROR: Seleccione una opcion entre %d y %d: ", minimo, maximo);
            limpiarBuffer();
            continue;
        }
        
        limpiarBuffer();
        return valor;
    }
}

int validarNumZonas() {
    int valor;
    int resultado;
    
    while (1) {
        printf("Ingrese el numero de zonas a monitorear (%d a %d): ", MIN_ZONAS, MAX_ZONAS);
        resultado = scanf("%d", &valor);
        
        if (resultado != 1) {
            printf("ERROR: Debe ingresar un numero valido.\n");
            limpiarBuffer();
            continue;
        }
        
        if (valor < MIN_ZONAS || valor > MAX_ZONAS) {
            printf("ERROR: El numero de zonas debe estar entre %d y %d.\n", MIN_ZONAS, MAX_ZONAS);
            limpiarBuffer();
            continue;
        }
        
        limpiarBuffer();
        printf("Sistema configurado para %d zonas.\n", valor);
        return valor;
    }
}

void ingresarNombresZonas(Zona *zonas, int num_zonas) {
    printf("\n--- INGRESO DE NOMBRES DE ZONAS ---\n");
    for (int i = 0; i < num_zonas; i++) {
        printf("Ingrese el nombre de la Zona %d: ", i + 1);
        fgets(zonas[i].nombre, sizeof(zonas[i].nombre), stdin);
        
        size_t len = strlen(zonas[i].nombre);
        if (len > 0 && zonas[i].nombre[len - 1] == '\n') {
            zonas[i].nombre[len - 1] = '\0';
        }
        
        if (strlen(zonas[i].nombre) == 0) {
            printf("ERROR: El nombre no puede estar vacio. Intente de nuevo.\n");
            i--;
        }
    }
    printf("\nZonas configuradas exitosamente.\n");
}
