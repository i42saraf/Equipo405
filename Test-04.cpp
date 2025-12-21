#include <sstream>
#include <iostream>

TEST(GenerarInformeTutorTest, TutorNoExiste) {
    estudiantes_globales.clear();
    tutores_globales.clear();
    asignaciones_globales.clear();
    datos_academicos_globales.clear();

    testing::internal::CaptureStdout();
    generarInformeTutor(999);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("ERROR: No se encontró el tutor con ID 999"));
}
