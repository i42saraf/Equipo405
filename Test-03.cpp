#include <sstream>
#include <iostream>

TEST(ChatHU03Test, IDInvalidoAlEnviar) {
    Usuario usr{1, "Alice"};
    Usuario bob{2, "Bob"};
    Sistema sistema;
    sistema.set_usuario_actual(&usr);
    sistema.set_chats_disponibles({bob});

    std::istringstream input{"2\n999\n4\n"};  // enviar → ID inválido → volver
    std::ostringstream output;
    InterfazStub interfaz(input, output);

    ejecutar_chat_hu03(interfaz, sistema);

    // No debe haber mensajes enviados
    EXPECT_TRUE(sistema.get_mensajes_enviados().empty());

    // Debe haber mensaje de error
    EXPECT_NE(output.str().find("Destinatario no válido"), std::string::npos);
}