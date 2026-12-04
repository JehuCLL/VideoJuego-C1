#pragma once
#include "Geometria.hpp"

namespace juego
{
/// Estado de teclado y mouse que ControladorJuego entrega a Partida::actualizar().
struct Entrada
{
    bool arriba = false, abajo = false, izquierda = false, derecha = false, disparoPulsado = false;
    bool pausaPulsada = false, reinicioPulsado = false;
    Vector2J raton{180, 104};
    /// Evita que una tecla quede activa al perder foco o terminar la partida.
    void limpiarTeclas()
    {
        arriba = abajo = izquierda = derecha = disparoPulsado = pausaPulsada = reinicioPulsado = false;
    }
};

/// Datos del personaje controlado por el usuario.
struct Jugador
{
    Vector2J posicion{80, 120}, punteria{1, 0};
    int vida = 100, vidaMaxima = 100;
    /// Caja rectangular usada en colisiones y para calcular el centro.
    RectanguloJ limites() const
    {
        return {posicion.x, posicion.y, TamanoJugador, TamanoJugador};
    }
    /// Evita que la vida sea menor que cero o mayor que vidaMaxima.
    void fijarVida(int valor)
    {
        vida = std::clamp(valor, 0, vidaMaxima);
    }
};

/// Un mismo tipo representa Baba y Rapido; crearEnemigo() ajusta sus valores.
struct Enemigo
{
    Vector2J posicion{}, orientacion{1, 0};
    enum class Tipo
    {
        Baba,
        Rapido
    } tipo = Tipo::Baba;
    int vida = 3, vidaMaxima = 3, puntosOtorgados = 100;
    float velocidad = 72, intervaloAtaque = 1.4f, velocidadProyectil = 225;
    float temporizadorDisparo = 0.9f, destelloImpacto = 0;
    bool vivo = true;
    RectanguloJ limites() const
    {
        return {posicion.x, posicion.y, TamanoEnemigo, TamanoEnemigo};
    }
};

/// Disparo del jugador o de un enemigo, con daño y duración propios.
struct Proyectil
{
    Vector2J posicion{}, velocidadVector{};
    float duracion = 2.2f;
    bool enemigo = false, activo = true;
    int dano = 1;
    RectanguloJ limites() const
    {
        return {posicion.x - 4, posicion.y - 4, 8, 8};
    }
};

/// Objeto que Partida::revisarLlaves() marca como recogido al tocarlo.
struct Llave
{
    Vector2J posicion{};
    bool recogida = false;
    RectanguloJ limites() const
    {
        return {posicion.x, posicion.y, 20.0f, 20.0f};
    }
};

/// Salida cuya apertura depende de las llaves recogidas en su propia sala.
struct Puerta
{
    RectanguloJ limites{};
    int llavesNecesarias = 1;
    bool esSalidaFinal = false;
    bool abierta = false;
};

} // namespace juego
