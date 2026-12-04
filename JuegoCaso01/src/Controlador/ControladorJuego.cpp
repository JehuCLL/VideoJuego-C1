#include "ControladorJuego.hpp"
#include "MedidorSesion.hpp"
#include "raylib.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

bool ControladorJuego::leerEntrada()
{
    const auto ratonPantalla = GetMousePosition();
    const auto raton = vista_.pantallaAMundo(ratonPantalla);
    bool accion = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_D) ||
                  IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) ||
                  IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || raton.x != partida_.entrada.raton.x ||
                  raton.y != partida_.entrada.raton.y;
    partida_.entrada.arriba = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
    partida_.entrada.abajo = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
    partida_.entrada.izquierda = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    partida_.entrada.derecha = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    partida_.entrada.disparoPulsado = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && vista_.dentroDelJuego(ratonPantalla);
    partida_.entrada.pausaPulsada = IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE);
    partida_.entrada.reinicioPulsado = IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER);
    partida_.entrada.raton = {raton.x, raton.y};
    if (partida_.estado == juego::EstadoPartida::Jugando && IsKeyPressed(KEY_R))
        partida_.reiniciar();
    return accion;
}

int ControladorJuego::ejecutar()
{
    InitWindow(juego::Ancho, juego::Alto, "Caso 1 - Exploracion y combate 2D");
    if (!IsWindowReady())
    {
        TraceLog(LOG_ERROR, "No se pudo crear la ventana del juego");
        return 1;
    }
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    HideCursor();
    vista_.cargar();
    audio_.iniciar();
    MedidorSesion medidor;
    constexpr int resoluciones[3][2] = {{800, 600}, {1280, 720}, {1920, 1080}};
    int indiceResolucion = 0;
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F8))
        {
            indiceResolucion = (indiceResolucion + 1) % 3;
            SetWindowSize(resoluciones[indiceResolucion][0], resoluciones[indiceResolucion][1]);
        }
        const bool tieneFoco = IsWindowFocused();
        const auto tiempoEntrada = std::chrono::steady_clock::now();
        bool accion = false;
        if (tieneFoco)
        {
            accion = leerEntrada();
            partida_.actualizar(GetFrameTime());
        }
        else
        {
            partida_.entrada.limpiarTeclas();
        }
        audio_.reproducir(partida_.eventos);
        partida_.eventos.clear();
        BeginDrawing();
        vista_.dibujar(partida_, tieneFoco, latenciaP95Ms_, cantidadMuestras_);
        EndDrawing();
        medidor.registrarFotograma();
        if (accion)
        {
            const auto dibujado = std::chrono::steady_clock::now();
            float ms = std::chrono::duration<float, std::milli>(dibujado - tiempoEntrada).count();
            muestrasLatencia_[cantidadMuestras_ % muestrasLatencia_.size()] = ms;
            ++cantidadMuestras_;
            auto ordenadas = muestrasLatencia_;
            auto n = std::min<std::size_t>(cantidadMuestras_, ordenadas.size());
            std::sort(ordenadas.begin(), ordenadas.begin() + n);
            latenciaP95Ms_ = ordenadas[(95 * n + 99) / 100 - 1];
        }
    }

    if (!medidor.guardarInforme(std::filesystem::path(GetApplicationDirectory())))
        TraceLog(LOG_WARNING, "No se pudo guardar sprint04_medicion.txt");
    vista_.liberar();
    audio_.cerrar();
    CloseWindow();
    return 0;
}
