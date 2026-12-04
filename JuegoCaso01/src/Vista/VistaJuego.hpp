#pragma once
#include "../Modelo/Partida.hpp"
#include "RecursosGraficos.hpp"
#include "raylib.h"
/// Presenta el estado de Partida sin cambiar sus reglas.
class VistaJuego
{
  public:
    /// ControladorJuego la llama al iniciar; delega la carga de PNG.
    void cargar();
    /// ControladorJuego la llama al cerrar; libera texturas.
    void liberar();
    /// Convierte el mouse de píxeles de ventana a coordenadas lógicas de 800 × 600.
    juego::Vector2J pantallaAMundo(Vector2 posicionPantalla) const;
    /// Indica si el mouse está dentro de la imagen, excluyendo las bandas negras.
    bool dentroDelJuego(Vector2 posicionPantalla) const;
    /// ControladorJuego la llama en cada fotograma, entre BeginDrawing y EndDrawing.
    void dibujar(const juego::Partida &partida, bool tieneFoco, float latenciaP95Ms, unsigned muestras) const;

  private:
    Rectangle areaVisible() const;
    /// dibujarSala() la llama para representar apertura y salida final.
    static void dibujarPuerta(const juego::Puerta &puerta);
    /// dibujar() la llama para pintar suelo, muros y puerta.
    static void dibujarSala(const juego::Partida &partida);
    /// dibujar() la llama para personajes, llaves y proyectiles.
    void dibujarActores(const juego::Partida &partida) const;
    /// dibujarIndicadores() la llama para pausa, derrota o victoria.
    static void dibujarEstado(const juego::Partida &partida);
    /// dibujar() la llama para el HUD y el cursor.
    static void dibujarIndicadores(const juego::Partida &partida, bool tieneFoco, float latenciaP95Ms,
                                   unsigned muestras);
    RecursosGraficos recursos_;
    RenderTexture2D lienzo_{};
};
