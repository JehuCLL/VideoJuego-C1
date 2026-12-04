#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <utility>
#include <vector>

/// Recoge datos de una sesión real sin modificar las reglas de la partida.
class MedidorSesion
{
  public:
    MedidorSesion();
    /// ControladorJuego la llama después de EndDrawing() en cada fotograma.
    void registrarFotograma();
    /// Escribe sprint04_medicion.txt junto al ejecutable al cerrar el juego.
    bool guardarInforme(const std::filesystem::path &directorio) const;

  private:
    using Reloj = std::chrono::steady_clock;
    static std::size_t memoriaProcesoBytes();

    Reloj::time_point inicio_;
    Reloj::time_point fotogramaAnterior_;
    Reloj::time_point ultimaMuestraMemoria_;
    std::uint64_t fotogramas_ = 0;
    std::uint64_t fotogramasPrimerosCinco_ = 0;
    std::uint64_t pausasMayores100Ms_ = 0;
    double segundosPrimerosCinco_ = 0.0;
    double fotogramaMasLargoMs_ = 0.0;
    std::size_t memoriaInicial_ = 0;
    std::size_t memoriaPico_ = 0;
    std::size_t memoria30Min_ = 0;
    unsigned siguienteMinuto_ = 1;
    std::vector<std::pair<unsigned, std::size_t>> memoriaPorMinuto_;
};
