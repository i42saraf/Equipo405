// HU-05.cpp - Implementación de la historia de usuario:
// "Como tutor quiero recibir notificaciones automáticas sobre problemas académicos,
// alertas del servicio de vigilancia o necesidades especiales de mis estudiantes
// para brindarles el apoyo necesario."

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>

#include "clases.h"
// --- DECLARACIÓN DE CLASES (solo para referencia, NO se incluyen en este archivo) ---
// Las clases Receptor, Usuario, Interfaz, Base_de_datos, Sistema_de_avisos, Borrador, Sistema
// ya están definidas en otros archivos. Este archivo solo usa sus interfaces públicas.

// --- FUNCIONES AUXILIARES PARA HU-05 ---
// --- Función auxiliar: Simula si el estudiante tiene baja nota ---






// --- FUNCIÓN PRINCIPAL PARA EJECUTAR HU-05 ---
void ejecutar_HU_05(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n=== HU-05: Recepción de notificaciones automáticas ===" << std::endl;

    Usuario* usuario_actual = sistema.obtener_usuario_actual();
    if (!usuario_actual || !usuario_actual->tutor) {
        std::cout << "[HU-05] Error: Solo los tutores pueden recibir alertas." << std::endl;
        return;
    }

    int id_tutor = usuario_actual->get_id();

    while (true) {
        std::cout << "\n--- Menú de Notificaciones (HU-05) ---" << std::endl;
        std::cout << "1. Detectar eventos académicos y enviar alertas" << std::endl;
        std::cout << "2. Ver historial de alertas recibidas" << std::endl;
        std::cout << "3. Volver al menú principal" << std::endl;
        std::cout << "Seleccione una opción: ";

        std::string opcion;
        std::getline(std::cin, opcion);

        if (opcion == "1") {
            detectar_eventos_academicos(sistema, id_tutor);
        } else if (opcion == "2") {
            mostrar_historial_alertas();
        } else if (opcion == "3") {
            break;
        } else {
            std::cout << "Opción inválida." << std::endl;
        }
    }
}

// Función auxiliar: Mostrar historial de alertas (simulado)

