#include <sstream>
#include <iostream>

TEST(HU02Test, MenuMostradoCorrectamente) {
    Interfaz interfaz;
    Sistema sistema;
    Usuario tutor;
    ON_CALL(tutor, get_id()).WillByDefault(Return(123));
    ON_CALL(tutor, tutor()).WillByDefault(Return(true)); // Sí es tutor
    ON_CALL(sistema, obtener_usuario_actual()).WillByDefault(Return(&tutor));

    // Simulamos entrada: opción 4 (salir)
    std::istringstream input("4\n");
    std::cin.rdbuf(input.rdbuf()); // Redirigimos cin

    // Capturamos cout
    testing::internal::CaptureStdout();
    ejecutar_HU_02(interfaz, sistema);
    std::string output = testing::internal::GetCapturedStdout();

    // Verificamos que se muestre el menú y luego termine
    EXPECT_THAT(output, HasSubstr("--- Menú del Tutor (HU-02) ---"));
    EXPECT_THAT(output, HasSubstr("1. Ver panel de estudiantes asignados"));
    EXPECT_THAT(output, HasSubstr("4. Volver al menú principal"));
    EXPECT_THAT(output, HasSubstr("Seleccione una opción:")); // Se pide opción
    // No debería mostrar "Opción inválida" ni entrar en bucle infinito
}