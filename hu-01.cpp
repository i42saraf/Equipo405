// HU-01.cc

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>

#include "clases.h"


void realizarAsignacionTutores() {
    std::vector<Usuario*> estudiantes;
    std::vector<Usuario*> tutores;

    cargarUsuarios(estudiantes, tutores);

    if (estudiantes.empty() || tutores.empty()) {
        std::cout << "Advertencia: No hay suficientes estudiantes o tutores disponibles para realizar la asignación." << std::endl;
        guardarAsignaciones({});
        liberarMemoria(estudiantes, tutores);
        return;
    }

    std::map<Usuario*, Usuario*> asignaciones;
    std::map<Usuario*, int> carga_tutores;

    for (auto t : tutores) {
        carga_tutores[t] = 0;
    }

    for (auto estudiante : estudiantes) {
        Usuario* tutor_asignado = nullptr;

        // --- Búsqueda Prioritaria: Misma Rama con Capacidad ---
        for (auto tutor : tutores) {
            // Verificar rama correcta Y capacidad disponible
            if (tutor->get_rama() == estudiante->get_rama() && carga_tutores[tutor] < 15 ) {
                tutor_asignado = tutor;
            }
        }

        // --- Búsqueda Secundaria: Cualquier Rama con Capacidad ---
        if (!tutor_asignado) {
            for (auto tutor : tutores) {
                // Verificar capacidad disponible en cualquier rama
                if (carga_tutores[tutor] < 15 ) {
                    tutor_asignado = tutor;
                }
            }
        }

        // --- Asignar si se encontró un tutor con capacidad ---
        if (tutor_asignado != nullptr) {
            // CORRECCIÓN: La clave es el estudiante, el valor es el tutor
            asignaciones[estudiante] = tutor_asignado;
            carga_tutores[tutor_asignado]++;
        } else {
            // Este mensaje debería aparecer si no hay tutores con capacidad para el último estudiante, lo cual no debería pasar
            // Si aparece para varios estudiantes, significa que la lógica de búsqueda aún falla.
            std::cout << "ERROR: No se pudo asignar tutor al estudiante '"
                      << estudiante->get_nombre() << "' (ID: " << estudiante->get_id() << "). No hay tutores disponibles con capacidad (< 15)." << std::endl;
        }
    }

    // Imprimir las asignaciones antes de guardarlas
    imprimirAsignaciones(asignaciones);

    // Guardar todas las asignaciones encontradas
    guardarAsignaciones(asignaciones);

    // Liberar la memoria dinámica asignada para los objetos Usuario
    liberarMemoria(estudiantes, tutores);
}
