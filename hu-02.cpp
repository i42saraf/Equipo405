// HU-02.cpp - Implementación de la historia de usuario:
// "Como tutor quiero acceder a los datos personales y académicos de mis estudiantes asignados
// para poder asesorarlos de forma adecuada."

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#include "clases.h"
// --- DECLARACIÓN DE CLASES (solo para referencia, NO se incluyen en este archivo) ---
// Las clases Receptor, Usuario, Interfaz, Base_de_datos, Sistema_de_avisos, Borrador, Sistema
// ya están definidas en otros archivos. Este archivo solo usa sus interfaces públicas.

// --- FUNCIONES AUXILIARES PARA HU-02 ---

// Función auxiliar: Obtiene estudiantes asignados a un tutor (ahora basado en la base de datos real)
// Reemplazar la función auxiliar original:


// Función auxiliar: Muestra la ficha completa de un estudiante


// --- FUNCIÓN PRINCIPAL PARA EJECUTAR HU-02 ---
void ejecutar_HU_02(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n=== HU-02: Acceso a datos de estudiantes asignados ===" << std::endl;

    Usuario* usuario_actual = sistema.obtener_usuario_actual();
    if (!usuario_actual || !usuario_actual->tutor) {
        std::cout << "[HU-02] Error: Solo los tutores pueden ejecutar esta funcionalidad." << std::endl;
        return;
    }

    int id_tutor = usuario_actual->get_id();

    while (true) {
        std::cout << "\n--- Menú del Tutor (HU-02) ---" << std::endl;
        std::cout << "1. Ver panel de estudiantes asignados" << std::endl;
        std::cout << "2. Buscar estudiante por nombre o ID" << std::endl;
        std::cout << "3. Actualizar datos desde BD universitaria" << std::endl;
        std::cout << "4. Volver al menú principal" << std::endl;
        std::cout << "Seleccione una opción: ";

        std::string opcion;
        std::getline(std::cin, opcion);

        if (opcion == "1") {
            mostrar_panel_tutor(interfaz, sistema, id_tutor);
        } else if (opcion == "2") {
            buscar_estudiante_en_panel(interfaz, sistema, id_tutor);
        } else if (opcion == "3") {
            actualizar_datos_estudiantes_desde_bd_universidad(sistema, id_tutor);
        } else if (opcion == "4") {
            break;
        } else {
            std::cout << "Opción inválida." << std::endl;
        }
    }
}
