#include "AudioJuego.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

Sound AudioJuego::crearEfecto(float frecuencia, float segundos)
{
    constexpr unsigned frecuenciaMuestreo = 22050;
    const unsigned fotogramas = static_cast<unsigned>(frecuenciaMuestreo * segundos);
    std::vector<std::int16_t> muestras(fotogramas);
    constexpr float tau = 6.28318530718f;
    for (unsigned i = 0; i < fotogramas; ++i)
    {
        const float t = float(i) / frecuenciaMuestreo;
        const float ataque = std::min(1.0f, t / 0.005f);
        const float salida = std::min(1.0f, (segundos - t) / 0.04f);
        const float envolvente = std::max(0.0f, std::min(ataque, salida));
        muestras[i] = static_cast<std::int16_t>(std::sin(tau * frecuencia * t) * envolvente * 6000.0f);
    }
    Wave onda{fotogramas, frecuenciaMuestreo, 16, 1, muestras.data()};
    return LoadSoundFromWave(onda);
}

void AudioJuego::iniciar()
{
    InitAudioDevice();
    audioDisponible_ = IsAudioDeviceReady();
    if (!audioDisponible_)
        TraceLog(LOG_WARNING, "Audio no disponible: el juego continua en silencio");
    if (audioDisponible_)
    {
        efectos_[1] = crearEfecto(620.0f, 0.10f); // Disparo
        efectos_[2] = crearEfecto(180.0f, 0.12f); // Impacto
        efectos_[3] = crearEfecto(880.0f, 0.18f); // Llave
        efectos_[4] = crearEfecto(430.0f, 0.20f); // Puerta
        efectos_[5] = crearEfecto(660.0f, 0.30f); // Victoria
        efectos_[6] = crearEfecto(160.0f, 0.30f); // Derrota
        for (std::size_t i = 1; i < efectos_.size(); ++i)
        {
            if (IsSoundValid(efectos_[i]))
                SetSoundVolume(efectos_[i], 0.30f);
            else
                TraceLog(LOG_WARNING, "No se pudo crear el efecto de audio %d", static_cast<int>(i));
        }
    }
}
void AudioJuego::reproducir(const std::vector<juego::EventoSonido> &eventos)
{
    if (audioDisponible_)
    {
        std::array<bool, 7> reproducido{};
        unsigned cantidad = 0;
        for (const auto evento : eventos)
        {
            const auto indice = static_cast<std::size_t>(evento);
            if (indice > 0 && indice < efectos_.size() && !reproducido[indice] && cantidad < 3 &&
                IsSoundValid(efectos_[indice]))
            {
                PlaySound(efectos_[indice]);
                reproducido[indice] = true;
                ++cantidad;
            }
        }
    }
}
void AudioJuego::cerrar()
{
    if (audioDisponible_)
    {
        for (auto &efecto : efectos_)
            if (IsSoundValid(efecto))
                UnloadSound(efecto);
        CloseAudioDevice();
    }
}
