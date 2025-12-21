#include <sstream>
#include <iostream>

TEST_F(HU05Test, DetectarEventos_PromedioBajo_GeneraAlerta) {
    Usuario tutor{100, true, "Dr. Smith"};
    Usuario est{200, false, "Ana López"};

    EXPECT_CALL(sistema, obtener_usuario_actual()).WillRepeatedly(Return(&tutor));

    // Simular: 1 estudiante
    EXPECT_CALL(db, obtener_estudiantes_de_tutor(100))
        .WillOnce(Return(std::vector<Usuario>{est}));

    // Simular: promedio bajo
    EXPECT_CALL(db, obtener_promedio_estudiante(200))
        .WillOnce(Return(2.7));

    // Simular: demás datos normales
    EXPECT_CALL(db, obtener_inasistencias_semana(200))
        .WillOnce(Return(1));
    EXPECT_CALL(db, obtener_alertas_vigilancia_recientes(200))
        .WillOnce(Return(std::vector<IBaseDeDatos::AlertaVigilancia>{}));
    EXPECT_CALL(db, obtener_necesidades_especiales_activas(200))
        .WillOnce(Return(std::vector<IBaseDeDatos::NecesidadEspecial>{}));

    // Esperamos exactamente 1 llamada a enviar_aviso
    EXPECT_CALL(avisos, enviar_aviso(
        100,
        "[Académico] El estudiante Ana López tiene promedio bajo: 2.700000",
        _,  // fecha (no la verificamos exacta)
        "académico"
    )).Times(1);

    detectar_eventos_academicos(sistema, 100);
}