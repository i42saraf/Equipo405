// HU-06.cpp - Implementación de la historia de usuario:
// "Como coordinador quiero tener acceso completo a toda la información del sistema
// para supervisar el correcto funcionamiento del programa de tutorías."

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#include "clases.h"

// --- DECLARACIÓN DE CLASES (solo para referencia, NO se incluyen en este archivo) ---
// Las clases Receptor, Usuario, Interfaz, Base_de_datos, Sistema_de_avisos, Borrador, Sistema
// ya están definidas en otros archivos. Este archivo solo usa sus interfaces públicas.



// --- FUNCIÓN PRINCIPAL PARA EJECUTAR HU-06 ---
void ejecutar_HU_06(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n=== HU-06: Acceso completo para coordinador ===" << std::endl;

    Usuario* usuario_actual = sistema.obtener_usuario_actual();
    if (!usuario_actual || !usuario_actual->coordinator) {
        std::cout << "[HU-06] Error: Solo los coordinadores pueden acceder a esta funcionalidad." << std::endl;
        return;
    }

    int id_coordinador = usuario_actual->get_id();

    while (true) {
        std::cout << "\n--- Menú del Coordinador (HU-06) ---" << std::endl;
        std::cout << "1. Ver panel de administración" << std::endl;
        std::cout << "2. Buscar usuario por nombre o ID" << std::endl;
        std::cout << "3. Volver al menú principal" << std::endl;
        std::cout << "Seleccione una opción: ";

        std::string opcion;
        std::getline(std::cin, opcion);

        if (opcion == "1") {
            mostrar_panel_administracion(interfaz, sistema, id_coordinador);
        } else if (opcion == "2") {
            buscar_usuario_en_panel(interfaz, sistema, id_coordinador);
        } else if (opcion == "3") {
            break;
        } else {
            std::cout << "Opción inválida." << std::endl;
        }
    }
}
