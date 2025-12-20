#include "clases.h"

void ejecutar_HU_06_simulado(Interfaz& interfaz, Sistema& sistema) {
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
void generarInformeTutor_simulado(int id_tutor) {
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
void reasignarEstudiantesBajaTutor_simulado(int id_tutor_baja) {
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
void ejecutar_HU_05_simulado(Interfaz& interfaz, Sistema& sistema) {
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


void ejecutar_HU_02_simulado(Interfaz& interfaz, Sistema& sistema) {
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
//Codigo necesario de hu-03
void ejecutar_chat_simulacion_hu03(Interfaz& interfaz, Sistema& sistema) {
    Usuario* usr = sistema.obtener_usuario_actual();
    if (!usr) {
        std::cout << "Error: No hay sesión iniciada para usar el chat." << std::endl;
        return;
    }

    std::string input_opcion;
    while (true) {
        std::cout << "\n--- Menú del Chat (HU-03) ---" << std::endl;
        std::cout << "1. Ver chats disponibles" << std::endl;
        std::cout << "2. Enviar mensaje" << std::endl;
        std::cout << "3. Ver historial de un chat" << std::endl;
        std::cout << "4. Volver" << std::endl;
        input_opcion = interfaz.obtener_input_usuario("Seleccione una opción: ");

        if (input_opcion == "1") {
            auto chats = sistema.ver_chats_disponibles(usr->get_id());
            interfaz.mostrar_lista_usuarios(chats);
        }
        else if (input_opcion == "2") {
            auto chats_disponibles = sistema.ver_chats_disponibles(usr->get_id());
            if (chats_disponibles.empty()) {
                std::cout << "No tienes usuarios con los que chatear." << std::endl;
                continue;
            }
            interfaz.mostrar_lista_usuarios(chats_disponibles);
            std::string input_id = interfaz.obtener_input_usuario("Ingrese el ID del destinatario: ");
            try {
                int dest_id = std::stoi(input_id);
                auto it = std::find_if(chats_disponibles.begin(), chats_disponibles.end(),
                                       [dest_id](const Usuario& u) { return u.get_id() == dest_id; });
                if (it != chats_disponibles.end()) {
                     std::string mensaje = interfaz.obtener_input_usuario("Escribe tu mensaje: ");
                     // Simular estado de conexión
                     bool conexion = true;
                     sistema.enviar_mensaje(usr->get_id(), dest_id, mensaje, conexion);
                } else {
                    std::cout << "Destinatario no válido o no puedes chatear con él." << std::endl;
                }
            } catch (...) {
                std::cout << "ID inválido." << std::endl;
            }
        }
        else if (input_opcion == "3") {
            auto chats_disponibles = sistema.ver_chats_disponibles(usr->get_id());
            if (chats_disponibles.empty()) {
                std::cout << "No tienes usuarios con los que chatear." << std::endl;
                continue;
            }
            interfaz.mostrar_lista_usuarios(chats_disponibles);
            std::string input_id = interfaz.obtener_input_usuario("Ingrese el ID del destinatario para ver el historial: ");
            try {
                int dest_id = std::stoi(input_id);
                auto it = std::find_if(chats_disponibles.begin(), chats_disponibles.end(),
                                       [dest_id](const Usuario& u) { return u.get_id() == dest_id; });
                if (it != chats_disponibles.end()) {
                     sistema.ver_historial_chat(usr->get_id(), dest_id);
                } else {
                    std::cout << "Destinatario no válido o no puedes chatear con él." << std::endl;
                }
            } catch (...) {
                std::cout << "ID inválido." << std::endl;
            }
        }
        else if (input_opcion == "4") {
            std::cout << "Saliendo del chat..." << std::endl;
            break;
        }
        else {
            std::cout << "Opción inválida." << std::endl;
        }
    }
}
void mostrar_menu_catalogo_por_rol(Interfaz& interfaz, Sistema& sistema, int user_id, const std::string& plataforma) {
    std::string rol;
    if (user_id == 1) {
        rol = "Estudiante";
    } else if (user_id == 2) {
        rol = "Tutor";
    } else if (user_id == 3) {
        rol = "Coordinador";
    } else {
        rol = "Desconocido"; // Para IDs no definidos
    }

    while (true) {
        std::cout << "\n--- Catálogo de Funcionalidades (" << plataforma << ") ---" << std::endl;
        std::cout << "Rol actual: " << rol << std::endl;
        std::cout << "----------------------------------------" << std::endl;

        if (rol == "Estudiante") {
            std::cout << "1. Chat (HU-03)" << std::endl;
            std::cout << "2. Salir" << std::endl;
        } else if (rol == "Tutor") {
            std::cout << "1. Chat (HU-03)" << std::endl;
            std::cout << "2. Acceder a datos de estudiantes asignados" << std::endl;
            std::cout << "3. Central de notificaciones" << std::endl;
            std::cout << "4. Salir" << std::endl;
        } else if (rol == "Coordinador") {
        	std::cout << "0. Panel de administración" << std::endl;
            std::cout << "1. Chat (HU-03)" << std::endl;
            std::cout << "2. Generar informe mensual del tutor" << std::endl;
            std::cout << "3. Dar de baja al tutor" << std::endl;
            std::cout << "4. Salir" << std::endl;
        } else {
            std::cout << "1. Chat (HU-03)" << std::endl;
            std::cout << "2. Salir" << std::endl;
        }

        std::string opcion = interfaz.obtener_input_usuario("Seleccione una opción: ");

        if (opcion == "1") {
            // Ejecutar el chat (HU-03)
            ejecutar_chat_simulacion_hu03(interfaz, sistema);
        }
        else if (opcion == "2" && rol == "Estudiante") {
        	std::cout << "Saliendo del catálogo..." << std::endl;
        	break;
        }

        else if (opcion == "2" && rol == "Tutor") {
            ejecutar_HU_02_simulado(interfaz, sistema);
        }
        else if (opcion == "3" && rol == "Tutor") {
        	ejecutar_HU_05_simulado(interfaz,sistema);
        }
        else if (opcion == "2" && rol == "Coordinador") {
            std::cout << "Ingrese el ID del tutor para generar informe: ";
            std::string input_id;
            std::getline(std::cin, input_id);
            try {
                int id_tutor_baja = std::stoi(input_id);
                generarInformeTutor_simulado(id_tutor_baja);
            } catch (...) {
                std::cout << "ID inválido." << std::endl;
            }
        }
        else if (opcion == "3" && rol == "Coordinador") {
        	std::string input_id = interfaz.obtener_input_usuario("Introduzca una id de tutor");
        	int proxima_baja = -1;
        	try {
        	    proxima_baja = std::stoi(input_id);
        	} catch (...) {
        	    std::cout << "ID inválida. Debe ser un número entero." << std::endl;
        	    return; // o break, o continue, según tu flujo
        	}
        	reasignarEstudiantesBajaTutor_simulado(proxima_baja);
        }
        else if (opcion == "0" && rol == "Coordinador") {
                    ejecutar_HU_06_simulado(interfaz, sistema);
        }
        else if (opcion == "4" && (rol == "Estudiante" || rol == "Tutor" || rol == "Coordinador")) {
            std::cout << "Saliendo del catálogo..." << std::endl;
            break;
        }
        else if (opcion == "2" && rol != "Estudiante" && rol != "Tutor" && rol != "Coordinador") {
            std::cout << "Función no disponible para este rol." << std::endl;
        }
        else if (opcion == "3" && rol != "Estudiante" && rol != "Tutor" && rol != "Coordinador") {
            std::cout << "Función no disponible para este rol." << std::endl;
        }
        else if (opcion == "4" && rol != "Estudiante" && rol != "Tutor" && rol != "Coordinador") {
            std::cout << "Saliendo del catálogo..." << std::endl;
            break;
        }
        else {
            std::cout << "Opción inválida." << std::endl;
        }
    }
}

void iniciar_sesion_web(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n[Acceso Web] --- Inicio de Sesión ---" << std::endl;
    interfaz.mostrar_lista_usuarios(sistema.get_base_datos().get_usuarios());
    std::string input_login = interfaz.obtener_input_usuario("Ingrese su ID de usuario (Web): ");
    int user_id_to_login = -1;
    try {
        user_id_to_login = std::stoi(input_login);
    } catch (...) {
        std::cout << "[Web] ID inválido." << std::endl;
        return;
    }
    sistema.iniciar_sesion(user_id_to_login);
}

void usar_chat_web(Interfaz& interfaz, Sistema& sistema) {
    Usuario* usr = sistema.obtener_usuario_actual();
    if (!usr) {
        std::cout << "[Web] Error: No hay sesión iniciada." << std::endl;
        return;
    }
    std::cout << "\n[Acceso Web] --- Chat ---" << std::endl;
    auto chats = sistema.ver_chats_disponibles(usr->get_id());
    interfaz.mostrar_lista_usuarios(chats);
    std::string mensaje = interfaz.obtener_input_usuario("Escribe un mensaje desde Web: ");
    int dest_id = usr->get_id() == 1 ? 2 : 1; // Mensaje fijo a otro usuario
    sistema.enviar_mensaje(usr->get_id(), dest_id, mensaje, true);
}

void iniciar_sesion_movil(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n[Acceso Móvil] --- Inicio de Sesión ---" << std::endl;
    interfaz.mostrar_lista_usuarios(sistema.get_base_datos().get_usuarios());
    std::string input_login = interfaz.obtener_input_usuario("Ingrese su ID de usuario (Móvil): ");
    int user_id_to_login = -1;
    try {
        user_id_to_login = std::stoi(input_login);
    } catch (...) {
        std::cout << "[Móvil] ID inválido." << std::endl;
        return;
    }
    sistema.iniciar_sesion(user_id_to_login);
}

void usar_chat_movil(Interfaz& interfaz, Sistema& sistema) {
    Usuario* usr = sistema.obtener_usuario_actual();
    if (!usr) {
        std::cout << "[Móvil] Error: No hay sesión iniciada." << std::endl;
        return;
    }
    std::cout << "\n[Acceso Móvil] --- Chat ---" << std::endl;
    auto chats = sistema.ver_chats_disponibles(usr->get_id());
    interfaz.mostrar_lista_usuarios(chats);
    int dest_id = usr->get_id() == 1 ? 2 : 1; // Ver historial con el otro usuario
    sistema.ver_historial_chat(usr->get_id(), dest_id);
}

void mostrar_menu_principal(Interfaz& interfaz) {
    std::cout << "\n--- Menú Principal del Sistema (Web/Móvil) ---" << std::endl;
    std::cout << "1. Acceder desde Web" << std::endl;
    std::cout << "2. Acceder desde Móvil" << std::endl;
    std::cout << "3. Salir" << std::endl;
}

void ejecutar_acceso_hu07(Interfaz& interfaz, Sistema& sistema) {
    std::cout << "\n--- Accediendo al Sistema (HU-07) ---" << std::endl;
    std::cout << "Simulando diferentes plataformas..." << std::endl;

    // Simular inicio de sesión
    interfaz.mostrar_lista_usuarios(sistema.get_base_datos().get_usuarios());
    std::string input_login = interfaz.obtener_input_usuario("Ingrese su ID de usuario: ");
    int user_id_to_login = -1;
    try {
        user_id_to_login = std::stoi(input_login);
    } catch (...) {
        std::cout << "ID inválido." << std::endl;
        return;
    }

    if (!sistema.iniciar_sesion(user_id_to_login)) {
        std::cout << "No se pudo iniciar sesión." << std::endl;
        return;
    }

    Usuario* usr = sistema.obtener_usuario_actual();
    if (!usr) {
        std::cout << "Error interno: usuario no encontrado después de iniciar sesión." << std::endl;
        return;
    }

    std::string input_plataforma;
    std::cout << "\n--- Seleccione la plataforma de acceso ---" << std::endl;
    std::cout << "1. Web" << std::endl;
    std::cout << "2. Móvil" << std::endl;
    input_plataforma = interfaz.obtener_input_usuario("Seleccione plataforma (1 o 2): ");

    // Mostrar mensaje de bienvenida según plataforma
    if (input_plataforma == "1") {
        std::cout << "\n[Acceso Web] Bienvenido, " << usr->get_nombre() << "!" << std::endl;
    } else if (input_plataforma == "2") {
        std::cout << "\n[Acceso Móvil] Bienvenido, " << usr->get_nombre() << "!" << std::endl;
    } else {
        std::cout << "Plataforma inválida." << std::endl;
        return;
    }

    // Ahora mostramos el CATÁLOGO de opciones según el ID del usuario (que define el rol)
    mostrar_menu_catalogo_por_rol(interfaz, sistema, user_id_to_login, input_plataforma);
}
