#pragma once

#include "../Modelo/Partida.hpp"
#include "../Sonido/AudioJuego.hpp"
#include "../Vista/VistaJuego.hpp"
#include <array>
#include <chrono>

// Lee la entrada del jugador y coordina la actualización, el dibujo y el sonido.
class ControladorJuego
{
  public:
    /// Llamada desde main(); ejecuta el ciclo ventana → entrada → modelo → audio → vista.
    int ejecutar();

  private:
    /// Llamada cada fotograma con foco; copia teclado y mouse a partida_.entrada.
    bool leerEntrada();
    juego::Partida partida_;
    VistaJuego vista_;
    AudioJuego audio_;
    std::array<float, 100> muestrasLatencia_{};
    unsigned cantidadMuestras_ = 0;
    float latenciaP95Ms_ = 0;
};
