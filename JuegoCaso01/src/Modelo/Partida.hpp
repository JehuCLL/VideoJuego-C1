#pragma once
#include "Sala.hpp"
#include <array>

namespace juego
{
/// Estado y reglas de las dos salas. No depende de raylib.
/// ControladorJuego llama a actualizar() una vez por fotograma.
class Partida
{
  public:
    // Estado público que la vista consulta y que el controlador alimenta con Entrada.
    Jugador jugador;
    Sala sala;
    Entrada entrada;
    EstadoPartida estado = EstadoPartida::Jugando;
    int indiceSala = 0;
    std::array<std::vector<Enemigo>, 2> enemigosPorSala;
    std::array<std::vector<Llave>, 2> llavesPorSala;
    std::array<std::vector<RectanguloJ>, 2> bloquesPorSala;
    std::vector<Proyectil> proyectiles;
    std::vector<EventoSonido> eventos;
    int puntos = 0;

    /// Crea una partida inicial mediante reiniciar().
    Partida();
    /// Devuelven las entidades de la sala actual; la vista usa las versiones const.
    std::vector<Enemigo> &enemigos();
    const std::vector<Enemigo> &enemigos() const;
    std::vector<Llave> &llaves();
    const std::vector<Llave> &llaves() const;
    /// Cantidad recogida únicamente en la sala actual; la vista y la puerta la consultan.
    int llavesEnSala() const;

    /// Restaura jugador, salas, enemigos, llaves y puntos. Llamada desde constructor y controlador.
    void reiniciar();

    /// Alterna Jugando/Pausado. Llamada desde actualizar() al recibir P o Esc.
    void alternarPausa();

    /// Cambia de sala si el índice es válido; conserva vida y puntos.
    void entrarSala(int indice);

    /// Añade un proyectil y el evento de sonido. Llamada desde actualizar() tras un clic.
    void dispararJugador();

    /// Coordina todas las reglas de un fotograma. Llamada desde ControladorJuego::ejecutar().
    void actualizar(float deltaTiempo);

  private:
    /// Configura una variante de enemigo; generarEnemigos() la utiliza.
    static Enemigo crearEnemigo(Vector2J posicion, Enemigo::Tipo tipo);

    /// Coloca y valida los enemigos de ambas salas. Llamada desde reiniciar().
    void generarEnemigos();

    /// Coloca dos llaves en cada sala. Llamada desde reiniciar().
    void generarLlaves();

    /// Abre la puerta al reunir llaves; evita repetir el evento de sonido.
    void actualizarPuerta();

    /// Recoge una llave cuando su caja se superpone con la del jugador.
    void revisarLlaves();

    /// Entra a la siguiente sala o activa victoria al cruzar una salida abierta.
    void revisarTransicion();

    /// Mueve en pasos cortos y consulta Sala::puedeOcupar() para cada paso.
    void moverJugador(float deltaTiempo);
    /// Intenta un paso y, si hay un bloque oscuro, lo empuja en ese mismo eje.
    bool intentarPaso(float dx, float dy);

    /// Mueve, orienta y dispara enemigos si existe línea de visión.
    void actualizarEnemigos(float deltaTiempo);

    /// Resuelve paredes, daño y puntos; retira los proyectiles inactivos.
    void actualizarProyectiles(float deltaTiempo);
};
} // namespace juego
