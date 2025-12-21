#include <sstream>
#include <iostream>

TEST(HU06Test, OpcionInvalidaMuestraError) {
    Interfaz interfaz;
    Sistema sistema;
    Usuario coordinador;

    ON_CALL(coordinador, get_id()).WillByDefault(Return(999));
    ON_CALL(coordinador, coordinador()).WillByDefault(Return(true));
    ON_CALL(sistema, obtener_usuario_actual()).WillByDefault(Return(&coordinador));

    // Simulamos entrada: opción inválida "5", luego opción 3 para salir
    std::istringstream input("5\n3\n");
    std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ejecutar_HU_06(interfaz, sistema);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, HasSubstr("Opción inválida."));
    EXPECT_THAT(output, HasSubstr("Seleccione una opción:")); // Pide nuevamente
    EXPECT_THAT(output, HasSubstr("Volver al menú principal")); // Se sale correctamente
}