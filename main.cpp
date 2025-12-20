#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#include "clases.h"

void realizarAsignacionTutores(); 
void ejecutar_acceso_hu07(Interfaz& interfaz, Sistema& sistema);


int main() {
    // Inicializar componentes del sistema
    Sistema sistema;
    Interfaz interfaz;

    Usuario estudiante1("Ana Gómez", 1, "estudiante", "", "Ingeniería Informática");
    Usuario tutor1("Dr. Juan López", 2, "tutor", "Informática", "");
    Usuario coordinador1("Prof. María Rodríguez", 3, "coordinador", "", "");

    sistema.get_base_datos().registrar_usuario(estudiante1);
    sistema.get_base_datos().registrar_usuario(tutor1);
    sistema.get_base_datos().registrar_usuario(coordinador1);

    // Asignar tutores automaticamente
    std::cout << "\nAsignando tutores automáticamente..." << std::endl;
    realizarAsignacionTutores();  // <-- Esta línea asigna tutores apenas inicia el programa

    std::string opcion;
    while (true){
        std::cout << "\n--- Menú de inicio de sesion ---" << std::endl;
        std::cout << "1. Iniciar sesion" << std::endl;
        std::cout << "0. Salir" << std::endl;

        std::getline(std::cin, opcion);

        if (opcion == "1") {
            ejecutar_acceso_hu07(interfaz, sistema);
        }
        else if (opcion == "0") {
            std::cout << "Saliendo del sistema..." << std::endl;
            break;
        }
        else {
            std::cout << "Opción inválida." << std::endl;
        }
    }

    return 0;
}