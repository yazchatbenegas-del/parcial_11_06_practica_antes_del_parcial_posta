#include <iostream>
#include "aerogenerador.h"

int main()
{
    // Creo el objeto Aerogenerador
    Aerogenerador aerogenerador;

    // Cargo los datos del archivo
    if (!aerogenerador.cargarDesdeArchivoBinario("wind_turbine.dat"))
    {
        std::cout << "Error al cargar el archivo wind_turbine.dat" << std::endl;
        return 1;
    }

    // Genero el reporte
    if (!aerogenerador.generarReporte("report.txt"))
    {
        std::cout << "Error al generar el reporte report.txt" << std::endl;
        return 1;
    }

    // Aviso si el programa terminó bien
    std::cout << "Programa terminado correctamente" << std::endl;
    return 0;
}
//para compilar el main es g++ -o main.cpp aerogenerador.cpp -std=c++17