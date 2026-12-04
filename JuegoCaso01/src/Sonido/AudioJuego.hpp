#pragma once
#include "../Modelo/Partida.hpp"
#include "raylib.h"
#include <array>
#include <vector>
/// Convierte los eventos del modelo en sonidos, sin intervenir en las reglas.
class AudioJuego
{
  public:
    /// ControladorJuego::ejecutar() la llama una vez; prepara dispositivo y efectos.
    void iniciar();
    /// El controlador la llama cada fotograma con los eventos recién generados.
    void reproducir(const std::vector<juego::EventoSonido> &eventos);
    /// El controlador la llama al cerrar para liberar sonidos y dispositivo.
    void cerrar();

  private:
    /// iniciar() la llama; sintetiza una onda corta con entrada y salida suaves.
    static Sound crearEfecto(float frecuencia, float segundos);
    bool audioDisponible_ = false;
    std::array<Sound, 7> efectos_{};
};
