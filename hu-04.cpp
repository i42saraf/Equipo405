
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip> // Para std::setprecision

#include "clases.h"
        // al compilar se deben incluir HU-01.cc y HU-08.cc para reutilizar las funciones cargarUsuarios(), liberarMemoria() y cargarAsignacionesActuales()


// Declarar funciones reutilizadas de HU-01.cc


// Declarar función reutilizada de HU-08.cc


// Declarar funciones propias de HU-04.cc



void generarInformeTutor(int id_tutor) {
    // Reutilizar cargarUsuarios de HU-01.cc
    std::vector<Usuario*> estudiantes_bd;
    std::vector<Usuario*> tutores_bd;
    cargarUsuarios(estudiantes_bd, tutores_bd);

    // Reutilizar cargarAsignacionesActuales de HU-08.cc
    std::map<int, int> asignaciones_actuales; // (id_estudiante, id_tutor)
    cargarAsignacionesActuales(asignaciones_actuales);

    // Cargar datos académicos
    std::map<int, std::pair<float, float>> datos_academicos;
    cargarDatosAcademicos(datos_academicos);

    // Buscar el objeto tutor en el vector de tutores
    Usuario* tutor_obj = nullptr;
    for (auto t : tutores_bd) {
        if (t->get_id() == id_tutor) {
            tutor_obj = t;
            break;
        }
    }

    if (!tutor_obj) {
        std::cout << "ERROR: No se encontró el tutor con ID " << id_tutor << " en la base de datos." << std::endl;
        liberarMemoria(estudiantes_bd, tutores_bd);
        return;
    }

    // Encontrar estudiantes asignados a este tutor usando el mapa cargado
    std::vector<Usuario*> estudiantes_asignados;
    for (auto est : estudiantes_bd) {
        int id_est = est->get_id();
        // En el mapa de HU-08, la clave es el estudiante
        if (asignaciones_actuales.count(id_est) && asignaciones_actuales[id_est] == id_tutor) {
            estudiantes_asignados.push_back(est);
        }
    }

    if (estudiantes_asignados.empty()) {
        std::cout << "INFO: El tutor (ID: " << id_tutor << ") no tiene estudiantes asignados." << std::endl;
        liberarMemoria(estudiantes_bd, tutores_bd);
        return;
    }

    // Ordenar estudiantes por nombre (opcional para el informe)
    std::sort(estudiantes_asignados.begin(), estudiantes_asignados.end(),
              [](const Usuario* a, const Usuario* b) { return a->get_nombre() < b->get_nombre(); });

    std::time_t now = std::time(0);
    char* time_str = std::ctime(&now);
    std::string fecha_str(time_str);
    fecha_str.pop_back(); // Quitar el salto de línea de ctime

    std::stringstream ss;
    ss << "Informe Mensual - Tutor: " << tutor_obj->get_nombre() << " (ID: " << id_tutor << ")\n";
    ss << "Generado el: " << fecha_str << "\n";
    ss << "Numero de estudiantes asignados: " << estudiantes_asignados.size() << "\n\n";

    for (auto est : estudiantes_asignados) {
        int id_est = est->get_id();
        ss << "----------------------------------------\n";
        ss << "Estudiante: " << est->get_nombre() << " (ID: " << id_est << ")\n";
        ss << "Rama: " << est->rama << "\n";
        ss << "Carrera: " << est->career << "\n";

        // Extraer datos académicos si existen
        if (datos_academicos.count(id_est)) {
            float nota = datos_academicos[id_est].first;
            float asistencia = datos_academicos[id_est].second;
            ss << "Asistencia: " << std::fixed << std::setprecision(2) << asistencia << "%\n";
            ss << "Calificaciones (promedio): " << std::fixed << std::setprecision(2) << nota << "\n";
        } else {
            ss << "Asistencia: No disponible\n";
            ss << "Calificaciones (promedio): No disponible\n";
        }

        // Datos simulados o por defecto para otros campos
        ss << "Observaciones del tutor: Requiere apoyo adicional en matemáticas.\n";
        ss << "Notas personalizadas: Motivar a asistir a sesiones de refuerzo.\n";
        ss << "----------------------------------------\n\n";
    }

    std::string contenido_informe = ss.str();
    std::string nombre_archivo = "informe_tutor_" + std::to_string(id_tutor) + ".txt";
    guardarInforme(nombre_archivo, contenido_informe);
    mostrarContenidoInforme(nombre_archivo);

    // Reutilizar liberarMemoria de HU-01.cc
    liberarMemoria(estudiantes_bd, tutores_bd);
}
