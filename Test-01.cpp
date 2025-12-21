#include <sstream>
#include <iostream>

TEST(AsignacionTutoresTest, ListaVaciaDevuelveMapaVacio) {
    std::vector<Usuario*> estudiantes, tutores;
    auto resultado = asignarTutores(estudiantes, tutores);
    EXPECT_TRUE(resultado.empty());
}