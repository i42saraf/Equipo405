

// --- Función que encapsula la lógica de HU-03 ---
/**
 * @brief Ejecuta la funcionalidad del chat integrado (HU-03).
 *        Requiere que un usuario haya iniciado sesión previamente en el objeto 'sistema'.
 * @param interfaz Objeto Interfaz para mostrar mensajes y obtener entrada del usuario.
 * @param sistema Objeto Sistema que contiene la lógica de negocio y datos del chat.
 */
#include "clases.h"

void ejecutar_chat_hu03(Interfaz& interfaz, Sistema& sistema) {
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

