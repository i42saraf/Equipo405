#ifndef CLASES_H
#define CLASES_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstring>
#include <ctime>
#include <iomanip>


class Receptor {
private:
    std::string nombre_;
    int id_;

public:
    int message_received; // + Almacena la id del recibimiento del mensaje

    // Constructor para inicializar los atributos privados
    Receptor(const std::string& n, int i) : nombre_(n), id_(i), message_received(0) {}

    // Getters para atributos privados si es necesario
    std::string get_nombre() const { return nombre_; }
    int get_id() const { return id_; }

    void cargar(const std::string& info) { /* ... */ } // + Envía una información y manda a que sea cargada
};

class Usuario {
private:
    std::string nombre_;
    int id_;
    std::string initial; // + Guarda la inicial de un usuario si es estudiante

public:
    std::string rama;   // + Guarda la rama
    std::string career; // + Guarda la carrera
    std::string rol;    // + Guarda el rol
    bool tutor;         // + True si es tutor
    bool student;       // + True si es estudiante
    bool coordinator;   // + Añadido para distinguir coordinador (no en el modelo original, pero útil para lógica como HU-03)

    // Constructor para inicializar los atributos
    Usuario(const std::string& n, int i, const std::string& rol, const std::string& r = "", const std::string& c = "")
        : nombre_(n), id_(i), initial(""), rama(r), career(c),
          tutor(rol == "tutor"), student(rol == "estudiante"), coordinator(rol == "coordinador") {
              if(student) initial = std::string(1, std::toupper(nombre_[0])); // Asignar inicial si es estudiante
          }

    // Getters para atributos privados si es necesario
    std::string get_nombre() const { return nombre_; }
    int get_id() const { return id_; }
    std::string get_initial() const { return initial; }
    std::string get_rama() const { return rama; }
    std::string getRol() const { return rol; }



    void clickear(); // + Con esta operación se interactúa con la interfaz
    void rellenar(const std::string& campo); // + El usuario rellena un campo de datos
    void introducir(int id_alumno, int id_problema); // + Introduce IDs (exclusivo coordinador)
};

class Interfaz {
public:
    int chat_icon;         // + Datos del icono del chat
    int send_icon;         // + Datos del icono de enviar
    int send_order;        // + ID para la orden de enviar mensaje
    int notification_icon; // + Datos del icono de avisos

    Interfaz() : chat_icon(101), send_icon(102), send_order(201), notification_icon(103) {}

    int enviar(int destino, const std::string& mensaje) { /* ... */ return 0; } // + Envía orden/dato al sistema
    void ensenar(const std::string& contenido) { std::cout << contenido << std::endl; } // + Muestra interfaz/mensajes

    // Métodos auxiliares para interacción con usuario (no en el modelo original, pero necesarios para la funcionalidad)
    std::string obtener_input_usuario(const std::string& prompt) {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);
        return input;
    }

    void mostrar_lista_usuarios(const std::vector<Usuario>& usuarios) {
        std::cout << "\n--- Lista de Usuarios Disponibles ---" << std::endl;
        for (const auto& u : usuarios) {
            std::string rol_str = u.tutor ? "Tutor" : (u.student ? "Estudiante" : (u.coordinator ? "Coordinador" : "Otro"));
            std::cout << "ID: " << u.get_id() << " - " << u.get_nombre() << " (" << rol_str << ")" << std::endl;
        }
        std::cout << "--------------------------------------" << std::endl;
    }
};

// Definición de struct Mensaje para ser usado por Base_de_datos
struct Mensaje {
    std::string remitente;
    std::string contenido;
    std::string timestamp;
};

class Base_de_datos { // Renombrado de "Base de datos"
private:
    // Atributo no especificado explícitamente en el modelo pero necesario para almacenar usuarios
    std::vector<Usuario> usuarios;
    // Atributo chat_data: El modelo dice "struct". Usamos un contenedor STL para simularlo.
    std::map<std::pair<int, int>, std::vector<Mensaje>, std::less<std::pair<int, int>>> chat_data; // + Almacena los datos de todos los chats

public:
    // Atributos como structs: Usamos vectores STL para simularlos.
    std::vector<Usuario> newStudent_list; // + Almacena los datos de los estudiantes de nuevo ingreso
    std::vector<Usuario> tutor_list;      // + Almacena los datos de los tutores
    std::vector<Usuario> optTutor;        // + Almacena los tutores óptimos
    std::vector<Usuario> freeTutor;       // + Almacena los tutores disponibles

// En class Base_de_datos, dentro de public:
std::vector<int> obtener_ids_estudiantes_asignados_a_tutor(int id_tutor) const {
    std::vector<int> ids_estudiantes;
    std::ifstream archivo("asignaciones.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir asignaciones.txt para lectura." << std::endl;
        return ids_estudiantes;
    }

    std::string linea;
    std::getline(archivo, linea); // Ignorar comentario

    int id_tut, id_est;
    while (archivo >> id_tut >> id_est) {
        if (id_tut == id_tutor) {
            ids_estudiantes.push_back(id_est);
        }
    }
    archivo.close();
    return ids_estudiantes;
}
    void registrar_usuario(const Usuario& usuario) {
        usuarios.push_back(usuario);
        if (usuario.student) {
            newStudent_list.push_back(usuario);
        } else if (usuario.tutor) {
            tutor_list.push_back(usuario);
        }
        // Registrar coordinadores si es necesario
    }

    Usuario* obtener_usuario_por_id(int user_id) {
        auto it = std::find_if(usuarios.begin(), usuarios.end(),
                               [user_id](const Usuario& u) { return u.get_id() == user_id; });
        return (it != usuarios.end()) ? &(*it) : nullptr;
    }

    std::pair<int, int> crear_chat_si_no_existe(int id1, int id2) {
        std::pair<int, int> ids = {std::min(id1, id2), std::max(id1, id2)};
        if (chat_data.find(ids) == chat_data.end()) {
            chat_data[ids] = {};
        }
        return ids;
    }

    void guardar_mensaje(int id1, int id2, const std::string& mensaje_texto, const std::string& remitente_nombre) {
        auto ids = crear_chat_si_no_existe(id1, id2);
        time_t now = time(0);
        char* time_str = ctime(&now);
        time_str[strlen(time_str) - 1] = '\0'; // Eliminar salto de línea

        Mensaje mensaje = {remitente_nombre, mensaje_texto, std::string(time_str)};
        chat_data[ids].push_back(mensaje);
    }

    std::vector<Mensaje> cargar_historial_chat(int id1, int id2) {
        auto ids = crear_chat_si_no_existe(id1, id2);
        auto it = chat_data.find(ids);
        return (it != chat_data.end()) ? it->second : std::vector<Mensaje>{};
    }

    void enviar_registro_chat() { /* ... */ } // + Envía un registro de chat
    void almacenar_(const std::string& mensaje) { /* ... */ } // - Recibe un mensaje y lo almacena

    // Getters para permitir acceso a las listas desde otras partes del sistema
    const std::vector<Usuario>& get_usuarios() const { return usuarios; }
    const std::vector<Usuario>& get_new_student_list() const { return newStudent_list; }
    const std::vector<Usuario>& get_tutor_list() const { return tutor_list; }
    // ... otros getters si es necesario
};

class Sistema_de_avisos { // Renombrado de "Sistema de avisos"
public:
    int unread;     // + ID del aviso de mensaje sin leer
    int behaviour;  // + ID del aviso por mal comportamiento

    Sistema_de_avisos() : unread(301), behaviour(302) {}

    void avisar(Receptor& receptor, int tipo_aviso, const std::string& detalles = "") {
        std::string tipo_str = (tipo_aviso == unread) ? "Mensaje Nuevo" : "Alerta Conducta";
        std::cout << "\n[NOTIFICACIÓN ENVIADA a " << receptor.get_nombre() << "] Tipo: " << tipo_str << ". Detalles: " << detalles << std::endl;
    }
};

class Borrador {
private:
    int empty=0; // + Es reemplazado por message una vez se escribe algo. ID error mensaje vacío

public:
    int network_failure=0; // + ID del error de fallo de conexión
    std::string message=""; // + Mensaje en proceso en el borrador

    Borrador() : network_failure(401), message(""), empty(402) {}

    void devolver(std::string& texto, int& codigo_error) {
        texto = message;
        codigo_error = empty; // Simplificación: siempre devuelve empty si hay algo
    }

    void guardar_borrador(const std::string& texto) {
        message = texto;
    }

    void limpiar_borrador() {
        message.clear();
    }
};

class Sistema {
private:
    Base_de_datos base_datos; // Ahora es un miembro, no una referencia
    Sistema_de_avisos sistema_avisos;
    Borrador borrador;

    int chat_id; // + Almacena la ID de los chats
    int emptyWarn_message; // + Almacena la ID del mensaje de falta de contenido
    int tryLater_message;  // + Almacena la ID del mensaje de error de conexión
    int id_usuario_actual = -1; // Estado de la sesión (no en el modelo original, pero útil)

    // Función auxiliar para verificar permisos (ejemplo de lógica de HU-03)
    bool verificar_permiso_chat(const Usuario& usuario1, const Usuario& usuario2) {
        if ((usuario1.tutor && usuario2.student) || (usuario1.student && usuario2.tutor)) return true;
        if ((usuario1.coordinator && usuario2.tutor) || (usuario1.tutor && usuario2.coordinator)) return true;
        if ((usuario1.coordinator && usuario2.student) || (usuario1.student && usuario2.coordinator)) return true;
        if (usuario1.tutor && usuario2.tutor) return false; // Tutor-tutor no permitido
        return false;
    }

    void dividirEstudiantes() { /* ... */ } // - Divide estudiantes por carrera e iniciales
    void dividirTutores() { /* ... */ }     // - Divide tutores por rama

public:
    Sistema()
        : chat_id(0), emptyWarn_message(501), tryLater_message(502) {}

    // Método para iniciar sesión (no en el modelo original, pero necesario)
    bool iniciar_sesion(int user_id) {
        Usuario* usuario = base_datos.obtener_usuario_por_id(user_id);
        if (usuario) {
            id_usuario_actual = user_id;
            std::cout << "[Sistema] Sesión iniciada como: " << usuario->get_nombre() << std::endl;
            return true;
        }
        std::cout << "[Sistema] Error: ID de usuario no encontrado." << std::endl;
        return false;
    }

    // Getter para el usuario actual (no en el modelo original, pero útil)
    Usuario* obtener_usuario_actual() {
        if (id_usuario_actual != -1) {
            return base_datos.obtener_usuario_por_id(id_usuario_actual);
        }
        return nullptr;
    }

    std::string pedirMensaje() { return borrador.message; } // + Pide el último mensaje del borrador

    // Método para enviar mensaje (implementación parcial de HU-03)
    void enviar_mensaje(int id_remitente, int id_destinatario, const std::string& mensaje_texto, bool conexion_activa = true) {
        Usuario* remitente = base_datos.obtener_usuario_por_id(id_remitente);
        Usuario* destinatario = base_datos.obtener_usuario_por_id(id_destinatario);

        if (!remitente || !destinatario) {
            std::cout << "[Sistema] Error: Uno de los usuarios no existe." << std::endl;
            return;
        }

        if (!conexion_activa) {
            std::cout << "[Sistema] Error: Sin conexión. Mensaje guardado en borrador." << std::endl;
            borrador.guardar_borrador(mensaje_texto);
            return;
        }

        if (mensaje_texto.empty() || mensaje_texto.find_first_not_of(' ') == std::string::npos) {
            std::cout << "[Sistema] Error: Mensaje vacío." << std::endl;
            return;
        }

        if (!verificar_permiso_chat(*remitente, *destinatario)) {
            std::cout << "[Sistema] Error: Comunicación no permitida." << std::endl;
            return;
        }

        base_datos.guardar_mensaje(id_remitente, id_destinatario, mensaje_texto, remitente->get_nombre());
        std::cout << "[Sistema] Mensaje guardado: '" << mensaje_texto << "' de " << remitente->get_nombre() << " a " << destinatario->get_nombre() << std::endl;

        Receptor receptor_temp(destinatario->get_nombre(), destinatario->get_id());
        sistema_avisos.avisar(receptor_temp, sistema_avisos.unread, "Nuevo mensaje de " + remitente->get_nombre());

        borrador.limpiar_borrador();
    }

    // Método para ver chats disponibles (implementación parcial de HU-03)
    std::vector<Usuario> ver_chats_disponibles(int user_id) {
        Usuario* usuario_actual = base_datos.obtener_usuario_por_id(user_id);
        if (!usuario_actual) return {};

        std::vector<Usuario> chats_posibles;
        for (auto& otro_usuario : base_datos.get_usuarios()) {
            if (otro_usuario.get_id() != user_id && verificar_permiso_chat(*usuario_actual, otro_usuario)) {
                chats_posibles.push_back(otro_usuario);
            }
        }
        return chats_posibles;
    }

    // Método para ver historial de chat (implementación parcial de HU-03)
    void ver_historial_chat(int id_usuario1, int id_usuario2) {
        auto historial = base_datos.cargar_historial_chat(id_usuario1, id_usuario2);
        std::cout << "\n--- Historial de Conversación entre ID " << id_usuario1 << " y ID " << id_usuario2 << " ---" << std::endl;
        if (historial.empty()) {
            std::cout << "No hay mensajes aún." << std::endl;
        } else {
            for (const auto& msg : historial) {
                std::cout << "[" << msg.timestamp << "] " << msg.remitente << ": " << msg.contenido << std::endl;
            }
        }
        std::cout << "--------------------------------------------------------" << std::endl;
    }

    // Getters para acceder a las bases de datos y sistemas internos desde otros módulos
    Base_de_datos& get_base_datos() { return base_datos; }
    Sistema_de_avisos& get_sistema_avisos() { return sistema_avisos; }
    Borrador& get_borrador() { return borrador; }

    void enviar(const std::string& info) { /* ... */ } // + Envía información a otras partes
    void cargar(const std::string& info) { /* ... */ } // + Envía info y manda a que sea cargada
    void guardar(const std::string& info) { /* ... */ } // + Envía info y manda a que sea guardada
    void asignar() { /* ... */ } // + Asigna tutor a estudiante (HU-01)
    void reasignar(int id_tutor_baja) { /* ... */ } // + Reasigna estudiantes de un tutor dado de baja (HU-08)
};
inline std::vector<Usuario> obtener_estudiantes_asignados(Sistema& sistema, int id_tutor) {
    Usuario* tutor = sistema.get_base_datos().obtener_usuario_por_id(id_tutor);
    if (!tutor || !tutor->tutor) return {};

    std::vector<Usuario> asignados;
    auto ids_estudiantes = sistema.get_base_datos().obtener_ids_estudiantes_asignados_a_tutor(id_tutor);

    for (int id_est : ids_estudiantes) {
        Usuario* est = sistema.get_base_datos().obtener_usuario_por_id(id_est);
        if (est && est->student) {
            asignados.push_back(*est);
        }
    }

    return asignados;
}
inline void mostrar_ficha_estudiante(Interfaz& interfaz, Sistema& sistema, int id_tutor, int id_estudiante) {
    Usuario* estudiante = sistema.get_base_datos().obtener_usuario_por_id(id_estudiante);
    if (!estudiante || !estudiante->student) {
        std::cout << "[Ficha Estudiante] Error: Estudiante no encontrado o no es un estudiante." << std::endl;
        return;
    }

    std::cout << "\n--- FICHA INDIVIDUAL DEL ESTUDIANTE ---" << std::endl;
    std::cout << "Nombre: " << estudiante->get_nombre() << std::endl;
    std::cout << "ID: " << estudiante->get_id() << std::endl;
    std::cout << "Inicial: " << estudiante->get_initial() << std::endl;
    std::cout << "Carrera: " << estudiante->career << std::endl;
    std::cout << "Rama (asignada): "
              << (estudiante->career.find("Ingeniería") != std::string::npos ? "Ingeniería" : "Otra")
              << " | "
              << (estudiante->career.find("Matemáticas") != std::string::npos ? "Matemáticas" : "Otra")
              << " | "
              << (estudiante->career.find("Biología") != std::string::npos ? "Biología" : "Otra")
              << std::endl;
    std::cout << "Fecha de registro: [Simulado] 2025-01-15" << std::endl;
    std::cout << "Estado académico: Activo" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    // Opcional: Mostrar historial de mensajes entre tutor y estudiante
    std::cout << "\n¿Mostrar historial de chat con este estudiante? (s/n): ";
    std::string resp;
    std::getline(std::cin, resp);
    if (resp == "s" || resp == "S") {
        sistema.ver_historial_chat(id_tutor, id_estudiante);
    }
}

// T-04: Diseño del panel del tutor — Mostrar lista de estudiantes asignados y acceso a ficha individual
inline void mostrar_panel_tutor(Interfaz& interfaz, Sistema& sistema, int id_tutor) {
    Usuario* tutor = sistema.obtener_usuario_actual();
    if (!tutor || !tutor->tutor) {
        std::cout << "[Panel Tutor] Error: Solo los tutores pueden acceder al panel." << std::endl;
        return;
    }

    std::cout << "\n--- Panel del Tutor: " << tutor->get_nombre() << " ---" << std::endl;

    // Obtener estudiantes asignados (simulación: buscamos por rama o carrera coincidente)
    auto estudiantes_asignados = obtener_estudiantes_asignados(sistema, id_tutor);

    if (estudiantes_asignados.empty()) {
        std::cout << "No tienes estudiantes asignados actualmente." << std::endl;
        return;
    }

    std::cout << "\n--- Lista de Estudiantes Asignados ---" << std::endl;
    for (const auto& estudiante : estudiantes_asignados) {
        std::cout << "ID: " << estudiante.get_id()
                  << " | Nombre: " << estudiante.get_nombre()
                  << " | Carrera: " << estudiante.career
                  << " | Inicial: " << estudiante.get_initial() << std::endl;
    }

    std::cout << "\n¿Deseas ver la ficha de un estudiante? (Ingresa ID o '0' para salir): ";
    std::string input_id;
    std::getline(std::cin, input_id);
    if (input_id == "0") return;

    try {
        int id_estudiante = std::stoi(input_id);
        mostrar_ficha_estudiante(interfaz, sistema, id_tutor, id_estudiante);
    } catch (...) {
        std::cout << "[Panel Tutor] ID inválido." << std::endl;
    }
}

// T-05: Integración con base de datos de la universidad — Actualizar datos desde BD externa
inline void actualizar_datos_estudiantes_desde_bd_universidad(Sistema& sistema, int id_tutor) {
    std::cout << "\n[Actualización BD Universitaria] Sincronizando datos de estudiantes asignados al tutor ID " << id_tutor << "..." << std::endl;

    Usuario* tutor = sistema.get_base_datos().obtener_usuario_por_id(id_tutor);
    if (!tutor || !tutor->tutor) {
        std::cout << "[Actualización] Error: Solo tutores pueden actualizar datos." << std::endl;
        return;
    }

    // Simular actualización: recargar lista de estudiantes nuevos
    auto estudiantes_actuales = sistema.get_base_datos().get_new_student_list();
    for (auto& estudiante : estudiantes_actuales) {
        if (estudiante.student && estudiante.career.find(tutor->rama) != std::string::npos) {
            // Simular actualización de campo académico
            estudiante.career = estudiante.career + " (Actualizado 2025)";
        }
    }

    std::cout << "[Actualización] Datos actualizados exitosamente para "
              << estudiantes_actuales.size() << " estudiantes." << std::endl;
}

// T-06: Configuración de permisos de acceso — Verificar que el tutor solo vea sus estudiantes
inline bool verificar_permiso_acceso_estudiante(int id_tutor, int id_estudiante, Sistema& sistema) {
    Usuario* tutor = sistema.get_base_datos().obtener_usuario_por_id(id_tutor);
    Usuario* estudiante = sistema.get_base_datos().obtener_usuario_por_id(id_estudiante);

    if (!tutor || !tutor->tutor || !estudiante || !estudiante->student) {
        return false;
    }

    // Lógica de permisos: solo si el estudiante está asignado al tutor (por rama o coincidencia)
    if (!tutor->rama.empty() && estudiante->career.find(tutor->rama) != std::string::npos) {
        return true;
    }

    return false;
}

// T-07: Creación de filtros y herramientas de búsqueda — Buscar por nombre o DNI
inline void buscar_estudiante_en_panel(Interfaz& interfaz, Sistema& sistema, int id_tutor) {
    Usuario* tutor = sistema.obtener_usuario_actual();
    if (!tutor || !tutor->tutor) {
        std::cout << "[Búsqueda] Error: Solo los tutores pueden buscar estudiantes." << std::endl;
        return;
    }

    std::cout << "\n--- Búsqueda de Estudiantes ---" << std::endl;
    std::cout << "Ingrese nombre o ID parcial (o '0' para cancelar): ";
    std::string query;
    std::getline(std::cin, query);

    if (query == "0") return;

    auto estudiantes_asignados = obtener_estudiantes_asignados(sistema, id_tutor);
    std::vector<Usuario> resultados;

    for (const auto& estudiante : estudiantes_asignados) {
        if (estudiante.get_nombre().find(query) != std::string::npos ||
            std::to_string(estudiante.get_id()).find(query) != std::string::npos) {
            resultados.push_back(estudiante);
        }
    }

    if (resultados.empty()) {
        std::cout << "No se encontraron estudiantes que coincidan con \"" << query << "\"." << std::endl;
    } else {
        std::cout << "\n--- Resultados de Búsqueda ---" << std::endl;
        for (const auto& est : resultados) {
            std::cout << "ID: " << est.get_id()
                      << " | Nombre: " << est.get_nombre()
                      << " | Carrera: " << est.career << std::endl;
        }
    }
}


inline bool simular_baja_nota(const Usuario& estudiante) {
    // Lógica simulada: 30% de probabilidad si es estudiante nuevo
    return (std::rand() % 100) < 30;
}

// --- Función auxiliar: Simula si el estudiante tiene ausencia ---
inline bool simular_ausencia(const Usuario& estudiante) {
    // Lógica simulada: 20% de probabilidad
    return (std::rand() % 100) < 20;
}

// --- Función auxiliar: Simula si el estudiante ha solicitado apoyo ---
inline bool simular_solicitud_apoyo(const Usuario& estudiante) {
    // Lógica simulada: 10% de probabilidad
    return (std::rand() % 100) < 10;
}

// --- Función auxiliar: Genera el mensaje de alerta ---
// --- Función auxiliar: Registra la alerta en un historial temporal ---
inline void registrar_alerta_en_historial(Sistema& sistema, int id_tutor, int id_estudiante,
                                   const std::string& motivo, const std::string& mensaje) {
    // Simulación: almacenar en una estructura temporal (en un sistema real, iría a BD)
    static std::vector<std::string> historial_alertas;

    time_t now = time(0);
    char* time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0'; // Eliminar salto de línea

    std::string registro = "[" + std::string(time_str) + "] Tutor ID: " + std::to_string(id_tutor) +
                           " | Estudiante ID: " + std::to_string(id_estudiante) +
                           " | Motivo: " + motivo +
                           " | Mensaje: \"" + mensaje + "\"";

    historial_alertas.push_back(registro);

    std::cout << "[Historial Alertas] Registro guardado: " << registro << std::endl;
}
inline std::string generar_mensaje_alerta(const std::string& motivo, const std::string& nombre_estudiante, int id_estudiante) {
    std::string texto = "¡Atención! El estudiante " + nombre_estudiante + " (ID: " + std::to_string(id_estudiante) + ") presenta: ";

    if (motivo.find("Baja nota") != std::string::npos) {
        texto += "una calificación insuficiente. ";
    }
    if (motivo.find("Ausencia") != std::string::npos) {
        texto += "ausencias recurrentes. ";
    }
    if (motivo.find("Solicitud de apoyo") != std::string::npos) {
        texto += "una solicitud de apoyo académico. ";
    }

    texto += "Revisa su expediente para brindarle el apoyo necesario.";

    return texto;
}

// --- Función auxiliar: Envía la alerta al tutor ---
inline void enviar_alerta_a_tutor(Sistema& sistema, int id_tutor, int id_estudiante, const std::string& motivo) {
    Usuario* tutor = sistema.get_base_datos().obtener_usuario_por_id(id_tutor);
    Usuario* estudiante = sistema.get_base_datos().obtener_usuario_por_id(id_estudiante);

    if (!tutor || !estudiante) {
        std::cout << "[Envío Alerta] Error: Tutor o estudiante no encontrado." << std::endl;
        return;
    }

    // Crear receptor temporal
    Receptor receptor(tutor->get_nombre(), tutor->get_id());

    // Obtener mensaje de alerta
    std::string mensaje_alerta = generar_mensaje_alerta(motivo, estudiante->get_nombre(), estudiante->get_id());

    // Registrar en historial
    registrar_alerta_en_historial(sistema, id_tutor, id_estudiante, motivo, mensaje_alerta);

    // Enviar notificación
    sistema.get_sistema_avisos().avisar(receptor, sistema.get_sistema_avisos().behaviour, mensaje_alerta);

    std::cout << "[Alerta Enviada] A tutor " << tutor->get_nombre()
              << " sobre estudiante " << estudiante->get_nombre() << "." << std::endl;
}



// T-18: Desarrollo del detector de eventos académicos — Simulación de detección de eventos relevantes
inline void detectar_eventos_academicos(Sistema& sistema, int id_tutor) {
    Usuario* tutor = sistema.get_base_datos().obtener_usuario_por_id(id_tutor);
    if (!tutor || !tutor->tutor) {
        std::cout << "[Detector Eventos] Error: Solo los tutores pueden recibir alertas." << std::endl;
        return;
    }

    std::cout << "\n[Detector de Eventos Académicos] Escaneando base de datos para eventos relevantes..." << std::endl;

    // Usar la nueva lógica de asignación basada en archivo
    std::vector<Usuario> estudiantes_asignados;
    auto ids_estudiantes = sistema.get_base_datos().obtener_ids_estudiantes_asignados_a_tutor(id_tutor);

    for (int id_est : ids_estudiantes) {
        Usuario* est = sistema.get_base_datos().obtener_usuario_por_id(id_est);
        if (est && est->student) {
            estudiantes_asignados.push_back(*est);
        }
    }

    for (const auto& estudiante : estudiantes_asignados) {
        // Simular detección de eventos: baja nota, ausencia, solicitud de apoyo
        bool tiene_baja_nota = simular_baja_nota(estudiante);
        bool tiene_ausencia = simular_ausencia(estudiante);
        bool tiene_solicitud_apoyo = simular_solicitud_apoyo(estudiante);

        if (tiene_baja_nota || tiene_ausencia || tiene_solicitud_apoyo) {
            std::string motivo = "";
            if (tiene_baja_nota) motivo += "Baja nota; ";
            if (tiene_ausencia) motivo += "Ausencia; ";
            if (tiene_solicitud_apoyo) motivo += "Solicitud de apoyo; ";

            enviar_alerta_a_tutor(sistema, id_tutor, estudiante.get_id(), motivo);
        }
    }

    std::cout << "[Detector Eventos] Escaneo completado." << std::endl;
}

// Función auxiliar: Obtiene estudiantes asignados a un tutor (reutilizada de HU-02)
// Reemplazar la función auxiliar original:


// --- Función auxiliar: Mostrar historial de alertas (simulado) ---
inline void mostrar_historial_alertas() {
    static std::vector<std::string> historial_alertas;

    if (historial_alertas.empty()) {
        std::cout << "\nNo hay alertas registradas aún." << std::endl;
        return;
    }

    std::cout << "\n--- Historial de Alertas Recibidas ---" << std::endl;
    for (const auto& alerta : historial_alertas) {
        std::cout << alerta << std::endl;
    }
    std::cout << "----------------------------------------" << std::endl;
}




inline void cargarUsuarios(std::vector<Usuario*>& estudiantes, std::vector<Usuario*>& tutores) {
    std::ifstream archivo("base_de_datos.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo base_de_datos.txt" << std::endl;
        return;
    }

    std::string linea;
    std::getline(archivo, linea); // Ignorar la primera línea de comentarios

    while (std::getline(archivo, linea)) {
        std::istringstream iss(linea);
        std::string id_str, tutor_str, estudiante_str, initial, nombre_completo, rama, carrera;

        if (!(iss >> id_str >> estudiante_str >> tutor_str >> initial >> nombre_completo >> rama >> carrera)) {
            continue; // Saltar líneas mal formateadas
        }

        size_t pos;
        while ((pos = nombre_completo.find('_')) != std::string::npos) {
             nombre_completo.replace(pos, 1, " ");
        }

        int id = std::stoi(id_str);

        bool es_tutor = (tutor_str == "1");
        bool es_estudiante = (estudiante_str == "1");

        if (rama == "NULL") rama = "";
        if (carrera == "NULL") carrera = "";

        Usuario* nuevo_usuario = new Usuario(nombre_completo, id, es_tutor ? "tutor" : es_estudiante ? "estudiante" : "desconocido", rama, carrera);

        if (es_estudiante) {
            estudiantes.push_back(nuevo_usuario);
        } else if (es_tutor) {
            tutores.push_back(nuevo_usuario);
        }
    }
    archivo.close();
}

inline void guardarAsignaciones(const std::map<Usuario*, Usuario*>& asignaciones) {
    std::ofstream archivo("asignaciones.txt"); // Sobrescribe el archivo
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo asignaciones.txt para escritura." << std::endl;
        return;
    }

    archivo << "/* id_tutor id_estudiante */" << std::endl;

    for (const auto& par : asignaciones) {
        Usuario* estudiante = par.first;
        Usuario* tutor = par.second;
        archivo << tutor->get_id() << " " << estudiante->get_id() << std::endl;
    }

    archivo.close();
    std::cout << "INFO: Las asignaciones se han guardado correctamente en 'asignaciones.txt'. Total asignaciones: " << asignaciones.size() << std::endl;
}

inline void imprimirAsignaciones(const std::map<Usuario*, Usuario*>& asignaciones) {
    std::cout << "\n--- Contenido del Mapa de Asignaciones ---" << std::endl;
    if (asignaciones.empty()) {
        std::cout << "El mapa de asignaciones está vacío." << std::endl;
    } else {
        for (const auto& par : asignaciones) {
            Usuario* estudiante = par.first;
            Usuario* tutor = par.second;
            // Imprime nombre y ID de estudiante y tutor
            std::cout << "Estudiante: " << estudiante->get_nombre()
                      << " (ID: " << estudiante->get_id() << ")"
                      << " <-Tutor-> "
                      << "Tutor: " << tutor->get_nombre()
                      << " (ID: " << tutor->get_id() << ")" << std::endl;
        }
    }
    std::cout << "--- Fin del Contenido del Mapa ---\n" << std::endl;
}

// Nueva función para liberar la memoria dinámica
inline void liberarMemoria(std::vector<Usuario*>& estudiantes, std::vector<Usuario*>& tutores) {
    // Liberar memoria para estudiantes
    for (auto ptr : estudiantes) {
        delete ptr;
    }
    estudiantes.clear(); // Vaciar el vector para evitar punteros colgantes

    // Liberar memoria para tutores
    for (auto ptr : tutores) {
        delete ptr;
    }
    tutores.clear(); // Vaciar el vector para evitar punteros colgantes
}


inline void cargarAsignacionesActuales(std::map<int, int>& asignaciones_actuales) {
    std::ifstream archivo("asignaciones.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo asignaciones.txt para lectura." << std::endl;
        return;
    }

    std::string linea;
    std::getline(archivo, linea); // Ignorar la primera línea de comentarios

    int id_tutor, id_estudiante;
    while (archivo >> id_tutor >> id_estudiante) {
        asignaciones_actuales[id_estudiante] = id_tutor; // Invertido para clave=estudiante, valor=tutor
    }
    archivo.close();
}

inline void guardarNuevasAsignaciones(const std::map<int, int>& nuevas_asignaciones) {
    std::ofstream archivo("asignaciones.txt"); // Sobrescribe el archivo
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo asignaciones.txt para escritura." << std::endl;
        return;
    }

    archivo << "/* id_tutor id_estudiante */" << std::endl;

    for (const auto& par : nuevas_asignaciones) {
        // El formato del archivo es id_tutor id_estudiante
        archivo << par.second << " " << par.first << std::endl;
    }

    archivo.close();
    std::cout << "INFO: Las nuevas asignaciones tras la baja se han guardado en 'asignaciones.txt'. Total reasignaciones: " << nuevas_asignaciones.size() << std::endl;
}




inline void cargarDatosAcademicos(std::map<int, std::pair<float, float>>& datos_academicos) {
    std::ifstream archivo("datos_academicos_alumnos.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo datos_academicos_alumnos.txt" << std::endl;
        return;
    }

    std::string linea;
    std::getline(archivo, linea); // Ignorar la primera línea de comentarios

    int id_alumno;
    std::string nombre_apellidos, rama, carrera;
    float nota_media, porcentaje_asistencia;

    while (archivo >> id_alumno >> nombre_apellidos >> rama >> carrera >> nota_media >> porcentaje_asistencia) {
        // Limpiar guiones bajos del nombre
        size_t pos;
        while ((pos = nombre_apellidos.find('_')) != std::string::npos) {
             nombre_apellidos.replace(pos, 1, " ");
        }
        // Limpiar guiones bajos de rama y carrera
        while ((pos = rama.find('_')) != std::string::npos) {
             rama.replace(pos, 1, " ");
        }
        while ((pos = carrera.find('_')) != std::string::npos) {
             carrera.replace(pos, 1, " ");
        }

        datos_academicos[id_alumno] = std::make_pair(nota_media, porcentaje_asistencia);
    }
    archivo.close();
}

inline void guardarInforme(const std::string& nombre_archivo, const std::string& contenido) {
    std::ofstream archivo(nombre_archivo);
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << nombre_archivo << " para escritura." << std::endl;
        return;
    }
    archivo << contenido;
    archivo.close();
    std::cout << "INFO: Informe guardado en " << nombre_archivo << std::endl;
}

inline void mostrarContenidoInforme(const std::string& nombreArchivo) {
    std::ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << nombreArchivo << std::endl;
        return;
    }

    std::cout << "\n--- Contenido del informe ---" << std::endl;
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::cout << linea << std::endl;
    }
    std::cout << "--- Fin del Contenido del informe ---\n" << std::endl;

    archivo.close();
}



// --- FUNCIONES AUXILIARES PARA HU-06 ---
// T-24: Implementación herramientas de búsqueda — Buscar por nombre o DNI
inline void buscar_usuario_en_panel(Interfaz& interfaz, Sistema& sistema, int id_coordinador) {
    Usuario* coordinador = sistema.obtener_usuario_actual();
    if (!coordinador || !coordinador->coordinator) {
        std::cout << "[Búsqueda] Error: Solo los coordinadores pueden buscar usuarios." << std::endl;
        return;
    }

    std::cout << "\n--- Búsqueda de Usuarios ---" << std::endl;
    std::cout << "Ingrese nombre o ID parcial (o '0' para cancelar): ";
    std::string query;
    std::getline(std::cin, query);

    if (query == "0") return;

    auto usuarios = sistema.get_base_datos().get_usuarios();
    std::vector<Usuario> resultados;

    for (const auto& usuario : usuarios) {
        if (usuario.get_nombre().find(query) != std::string::npos ||
            std::to_string(usuario.get_id()).find(query) != std::string::npos) {
            resultados.push_back(usuario);
        }
    }

    if (resultados.empty()) {
        std::cout << "No se encontraron usuarios que coincidan con \"" << query << "\"." << std::endl;
    } else {
        std::cout << "\n--- Resultados de Búsqueda ---" << std::endl;
        for (const auto& u : resultados) {
            std::string rol_str = u.tutor ? "Tutor" : (u.student ? "Estudiante" : (u.coordinator ? "Coordinador" : "Otro"));
            std::cout << "ID: " << u.get_id()
                      << " | Nombre: " << u.get_nombre()
                      << " | Rol: " << rol_str
                      << " | Carrera/Rama: " << (u.student ? u.career : u.rama) << std::endl;
        }
    }
}

// T-22: Diseño del panel de administración del coordinador — Mostrar estado general del sistema
inline void mostrar_panel_administracion(Interfaz& interfaz, Sistema& sistema, int id_coordinador) {
    Usuario* coordinador = sistema.obtener_usuario_actual();
    if (!coordinador || !coordinador->coordinator) {
        std::cout << "[Panel Coordinador] Error: Solo los coordinadores pueden acceder al panel de administración." << std::endl;
        return;
    }

    std::cout << "\n--- Panel de Administración del Coordinador ---" << std::endl;

    // Mostrar estadísticas generales
    auto usuarios = sistema.get_base_datos().get_usuarios();
    auto estudiantes = sistema.get_base_datos().get_new_student_list();
    auto tutores = sistema.get_base_datos().get_tutor_list();

    std::cout << "\n--- Estadísticas Generales ---" << std::endl;
    std::cout << "Total de usuarios registrados: " << usuarios.size() << std::endl;
    std::cout << "Total de estudiantes: " << estudiantes.size() << std::endl;
    std::cout << "Total de tutores: " << tutores.size() << std::endl;
    std::cout << "Total de coordinadores: "
              << std::count_if(usuarios.begin(), usuarios.end(), [](const Usuario& u) { return u.coordinator; })
              << std::endl;

    // Mostrar asignaciones actuales (usando archivo de asignaciones real)
    std::cout << "\n--- Asignaciones Actuales (Estudiantes por Tutor) ---" << std::endl;
    for (const auto& tutor : tutores) {
        // Obtener IDs de estudiantes asignados a este tutor desde el archivo
        auto ids_estudiantes = sistema.get_base_datos().obtener_ids_estudiantes_asignados_a_tutor(tutor.get_id());

        // Contar cuántos estudiantes tiene asignados
        int cantidad_asignados = ids_estudiantes.size();

        std::cout << "Tutor: " << tutor.get_nombre()
                  << " (ID: " << tutor.get_id() << ") | "
                  << "Estudiantes asignados: " << cantidad_asignados
                  << " | Rama: " << tutor.rama << std::endl;
    }

    std::cout << "\n¿Deseas buscar un usuario específico? (s/n): ";
    std::string respuesta;
    std::getline(std::cin, respuesta);
    if (respuesta == "s" || respuesta == "S") {
        buscar_usuario_en_panel(interfaz, sistema, id_coordinador);
    }
}

// Función auxiliar: Obtiene estudiantes asignados a un tutor (reutilizada de HU-02)
// Reemplazar la función auxiliar original:


// T-23: Implementación de permisos de acceso exclusivos — Verificar credenciales
inline bool verificar_credenciales_coordinador(int id_usuario, const std::string& password, Sistema& sistema) {
    Usuario* usuario = sistema.get_base_datos().obtener_usuario_por_id(id_usuario);
    if (!usuario || !usuario->coordinator) {
        return false;
    }

    // Simulación: en un sistema real, aquí se validarían credenciales reales
    // Por ahora, asumimos que cualquier coordinador con ID > 9990 tiene acceso
    return id_usuario >= 9990;
}
#endif
