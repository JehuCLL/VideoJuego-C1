#include "MedidorSesion.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#define NOMINMAX
#include <windows.h>
#include <psapi.h>

#pragma comment(lib, "psapi.lib")

std::size_t MedidorSesion::memoriaProcesoBytes()
{
    PROCESS_MEMORY_COUNTERS informacion{};
    return GetProcessMemoryInfo(GetCurrentProcess(), &informacion, sizeof(informacion)) ? informacion.WorkingSetSize
                                                                                        : 0;
}

MedidorSesion::MedidorSesion()
    : inicio_(Reloj::now()), fotogramaAnterior_(inicio_), ultimaMuestraMemoria_(inicio_),
      memoriaInicial_(memoriaProcesoBytes()), memoriaPico_(memoriaInicial_)
{
}

void MedidorSesion::registrarFotograma()
{
    const auto ahora = Reloj::now();
    const double segundos = std::chrono::duration<double>(ahora - inicio_).count();
    const double fotogramaMs = std::chrono::duration<double, std::milli>(ahora - fotogramaAnterior_).count();
    fotogramaAnterior_ = ahora;
    ++fotogramas_;

    if (segundos <= 300.0)
    {
        ++fotogramasPrimerosCinco_;
        segundosPrimerosCinco_ = segundos;
        if (fotogramaMs > 100.0)
            ++pausasMayores100Ms_;
        fotogramaMasLargoMs_ = std::max(fotogramaMasLargoMs_, fotogramaMs);
    }

    if (ahora - ultimaMuestraMemoria_ >= std::chrono::seconds(1))
    {
        const auto memoria = memoriaProcesoBytes();
        if (memoria != 0)
        {
            memoriaPico_ = std::max(memoriaPico_, memoria);
            if (segundos >= 1800.0 && memoria30Min_ == 0)
                memoria30Min_ = memoria;
            if (segundos >= siguienteMinuto_ * 60.0)
            {
                memoriaPorMinuto_.emplace_back(siguienteMinuto_, memoria);
                ++siguienteMinuto_;
            }
        }
        ultimaMuestraMemoria_ = ahora;
    }
}

bool MedidorSesion::guardarInforme(const std::filesystem::path &directorio) const
{
    const double duracion = std::chrono::duration<double>(Reloj::now() - inicio_).count();
    std::ofstream archivo(directorio / "sprint04_medicion.txt");
    if (!archivo)
        return false;

    constexpr double bytesPorMB = 1024.0 * 1024.0;
    archivo << std::fixed << std::setprecision(3);
    archivo << "Duracion_s=" << duracion << '\n';
    archivo << "Fotogramas_totales=" << fotogramas_ << '\n';
    archivo << "FPS_primeros_5_min="
            << (segundosPrimerosCinco_ > 0.0 ? fotogramasPrimerosCinco_ / segundosPrimerosCinco_ : 0.0) << '\n';
    archivo << "Pausas_mayores_100ms=" << pausasMayores100Ms_ << '\n';
    archivo << "Fotograma_mas_largo_ms=" << fotogramaMasLargoMs_ << '\n';
    archivo << "Memoria_inicial_MB=" << memoriaInicial_ / bytesPorMB << '\n';
    archivo << "Memoria_pico_MB=" << memoriaPico_ / bytesPorMB << '\n';
    archivo << "Memoria_a_30_min_MB=" << memoria30Min_ / bytesPorMB << '\n';
    archivo << "Memoria_final_MB=" << memoriaProcesoBytes() / bytesPorMB << '\n';
    archivo << "RNF01_sesion_completa=" << (duracion >= 300.0 ? "si" : "no") << '\n';
    archivo << "RNF05_sesion_completa=" << (duracion >= 1800.0 ? "si" : "no") << '\n';
    archivo << "Muestras_memoria_por_minuto (minuto, MB):\n";
    for (const auto &[minuto, memoria] : memoriaPorMinuto_)
        archivo << minuto << ',' << memoria / bytesPorMB << '\n';
    return archivo.good();
}
