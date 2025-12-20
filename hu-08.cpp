// HU-08.cc

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>

#include "clases.h"
    // al compilar se debe incluir HU-01.cc para reutilizar las funciones cargarUsuarios() y liberarMemoria()

// Declarar las funciones que se reutilizan de HU-01.cc

// Declarar funciones propias de HU-08.cc



void reasignarEstudiantesBajaTutor(int id_tutor_baja) {
    std::vector<Usuario*> estudiantes_bd;
    std::vector<Usuario*> tutores_bd;
    cargarUsuarios(estudiantes_bd, tutores_bd);

    std::map<int, int> asignaciones_actuales; // (id_estudiante, id_tutor_actual)
    cargarAsignacionesActuales(asignaciones_actuales);

    std::vector<int> estudiantes_a_reasignar;
    for (const auto& par : asignaciones_actuales) {
        int id_estudiante = par.first;
        int id_tutor_actual = par.second;
        if (id_tutor_actual == id_tutor_baja) {
            estudiantes_a_reasignar.push_back(id_estudiante);
            std::cout << "INFO: Estudiante " << id_estudiante << " necesita nuevo tutor (anterior: " << id_tutor_baja << ")." << std::endl;
        }
    }

    if (estudiantes_a_reasignar.empty()) {
        std::cout << "INFO: El tutor (ID: " << id_tutor_baja << ") no tenía estudiantes asignados o no se encontró en las asignaciones actuales." << std::endl;
        liberarMemoria(estudiantes_bd, tutores_bd);
        return;
    }

    std::map<Usuario*, int> carga_tutores_restantes; // (puntero_al_objeto_usuario, carga)
    std::map<int, Usuario*> mapa_id_tutor; // (id_tutor, puntero_al_objeto_usuario)

    // Inicializar carga para todos los tutores, EXCEPTO el de baja
    for (auto tutor : tutores_bd) {
        if (tutor->get_id() == id_tutor_baja) {
            // No se inicializa la carga ni se agrega al mapa de tutores disponibles
            continue;
        }
        carga_tutores_restantes[tutor] = 0;
        mapa_id_tutor[tutor->get_id()] = tutor;
    }

    // Actualizar carga con asignaciones actuales, EXCEPTO las del tutor de baja
    for (const auto& par : asignaciones_actuales) {
        int id_estudiante = par.first;
        int id_tutor = par.second;
        if (id_tutor != id_tutor_baja && mapa_id_tutor.count(id_tutor)) {
            carga_tutores_restantes[mapa_id_tutor[id_tutor]]++;
        }
    }

    std::map<int, int> nuevas_asignaciones = asignaciones_actuales; // Copia las asignaciones actuales
    std::map<int, Usuario*> mapa_id_estudiante; // (id_estudiante, puntero_al_objeto_usuario)
    for (auto est : estudiantes_bd) {
        mapa_id_estudiante[est->get_id()] = est;
    }

    for (int id_estudiante : estudiantes_a_reasignar) {
        Usuario* tutor_asignado = nullptr;
        Usuario* estudiante_obj = mapa_id_estudiante[id_estudiante];

        if (!estudiante_obj) {
            std::cout << "ERROR: No se encontró el objeto Usuario para el estudiante ID " << id_estudiante << std::endl;
            continue; // Saltar si no se encuentra el estudiante en la base de datos
        }

        // a. Buscar tutor de la misma rama/carrera con capacidad, excluyendo al de baja
        int min_carga_rama = 15;
        for (auto& par_carga : carga_tutores_restantes) { // Este bucle ahora solo itera sobre tutores disponibles
            Usuario* tutor_potencial = par_carga.first;
            int carga_actual = par_carga.second;
            if (tutor_potencial->rama == estudiante_obj->career && carga_actual < 15 && carga_actual < min_carga_rama) {
                 min_carga_rama = carga_actual;
                 tutor_asignado = tutor_potencial;
                 if(min_carga_rama == 0) break;
            }
        }

        // b. Si no hay tutores de la misma rama disponibles, buscar uno de otra rama con capacidad, excluyendo al de baja
        if (!tutor_asignado) {
            int min_carga_global = 15;
            for (auto& par_carga : carga_tutores_restantes) { // Este bucle ahora solo itera sobre tutores disponibles
                Usuario* tutor_potencial = par_carga.first;
                int carga_actual = par_carga.second;
                if (carga_actual < 15 && carga_actual < min_carga_global) {
                    min_carga_global = carga_actual;
                    tutor_asignado = tutor_potencial;
                    if(min_carga_global == 0) break;
                }
            }
        }

        // c. Actualizar asignación
        if (tutor_asignado) {
            nuevas_asignaciones[id_estudiante] = tutor_asignado->get_id();
            carga_tutores_restantes[tutor_asignado]++; // Actualizar la carga del nuevo tutor
            std::cout << "INFO: Estudiante " << id_estudiante << " reasignado al tutor " << tutor_asignado->get_id() << " (Carga actual: " << carga_tutores_restantes[tutor_asignado] << ")." << std::endl;
        } else {
            std::cout << "ERROR: No se pudo reasignar al estudiante " << id_estudiante << ". No hay tutores disponibles con capacidad (< 15)." << std::endl;
        }
    }

    // Guardar las nuevas asignaciones actualizadas
    guardarNuevasAsignaciones(nuevas_asignaciones);

    // Liberar memoria
    liberarMemoria(estudiantes_bd, tutores_bd);
}
