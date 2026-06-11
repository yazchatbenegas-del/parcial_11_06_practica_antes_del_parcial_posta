#include "aerogenerador.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <limits>

Aerogenerador::Aerogenerador()
    : inicio(nullptr), fin(nullptr), cantidad(0)
{
}

Aerogenerador::~Aerogenerador()
{
    liberarMemoria();
}

void Aerogenerador::agregarMuestra(const Muestra& muestra)
{
    // Creo un nodo nuevo para guardar la muestra
    Nodo* nuevo = new Nodo;
    nuevo->muestra = muestra;
    nuevo->siguiente = nullptr;

    if (inicio == nullptr)
    {
        inicio = nuevo;
        fin = nuevo;
    }
    else
    {
        fin->siguiente = nuevo;
        fin = nuevo;
    }

    cantidad++;
}

void Aerogenerador::liberarMemoria()
{
    // Libero todos los nodos de la lista
    Nodo* actual = inicio;
    while (actual)
    {
        Nodo* siguiente = actual->siguiente;
        delete actual;
        actual = siguiente;
    }
    inicio = nullptr;
    fin = nullptr;
    cantidad = 0;
}

double Aerogenerador::calcularDinero(double energia) const
{
    double dinero = 0.0;
    if (energia > 0.0)
    {
        if (energia <= 50.0)
        {
            dinero = energia * 4.9348;
        }
        else
        {
            dinero = 50.0 * 4.9348;
            dinero += (energia - 50.0) * 4.8924;
        }
    }
    return dinero;
}

bool Aerogenerador::cargarDesdeArchivoBinario(const char* nombreArchivo)
{
    // Abro el archivo binario
    std::ifstream archivo(nombreArchivo, std::ios::binary);
    if (!archivo)
    {
        return false;
    }

    while (true)
    {
        double T = 0.0;
        double VV = 0.0;
        double V = 0.0;
        double I = 0.0;

        archivo.read((char*)&T, sizeof(double));
        if (!archivo)
        {
            break;
        }

        archivo.read((char*)&VV, sizeof(double));
        if (!archivo)
        {
            break;
        }

        archivo.read((char*)&V, sizeof(double));
        if (!archivo)
        {
            break;
        }

        archivo.read((char*)&I, sizeof(double));
        if (!archivo)
        {
            break;
        }

        // Calculo la potencia y guardo la muestra
        Muestra muestra;
        muestra.T = T;
        muestra.VV = VV;
        muestra.V = V;
        muestra.I = I;
        muestra.P = V * I;

        // Guardo esta muestra en la lista
        agregarMuestra(muestra);
    }

    return true;
}

bool Aerogenerador::generarReporte(const char* nombreArchivoReporte) const
{
    if (inicio == nullptr || cantidad == 0)
    {
        return false;
    }

    double sumVV = 0.0;
    double sumV = 0.0;
    double sumI = 0.0;
    double sumP = 0.0;
    double sumVV2 = 0.0;
    double sumP2 = 0.0;
    double sumVVP = 0.0;

    double maxVV = std::numeric_limits<double>::lowest();
    double minVV = std::numeric_limits<double>::max();
    double maxV = std::numeric_limits<double>::lowest();
    double minV = std::numeric_limits<double>::max();
    double maxI = std::numeric_limits<double>::lowest();
    double minI = std::numeric_limits<double>::max();
    double maxP = std::numeric_limits<double>::lowest();
    double minP = std::numeric_limits<double>::max();

    int cortes = 0;
    double primerT = inicio->muestra.T;
    double ultimoT = primerT;

    // Recorro la lista para calcular los resultados
    Nodo* actual = inicio;
    while (actual)
    {
        const Muestra& m = actual->muestra;

        sumVV += m.VV;
        sumV += m.V;
        sumI += m.I;
        sumP += m.P;
        sumVV2 += m.VV * m.VV;
        sumP2 += m.P * m.P;
        sumVVP += m.VV * m.P;

        if (m.VV > maxVV)
        {
            maxVV = m.VV;
        }
        if (m.VV < minVV)
        {
            minVV = m.VV;
        }
        if (m.V > maxV)
        {
            maxV = m.V;
        }
        if (m.V < minV)
        {
            minV = m.V;
        }
        if (m.I > maxI)
        {
            maxI = m.I;
        }
        if (m.I < minI)
        {
            minI = m.I;
        }
        if (m.P > maxP)
        {
            maxP = m.P;
        }
        if (m.P < minP)
        {
            minP = m.P;
        }

        if (m.P < 10.0)
        {
            cortes++;
        }

        ultimoT = m.T;
        actual = actual->siguiente;
    }

    double mediaVV = sumVV / cantidad;
    double mediaV = sumV / cantidad;
    double mediaI = sumI / cantidad;
    double mediaP = sumP / cantidad;

    double dt = 0.0;
    if (cantidad > 1)
    {
        dt = (ultimoT - primerT) / (cantidad - 1);
    }

    double energia = 0.0;
    if (dt > 0.0)
    {
        energia = sumP * dt / 3600000.0;
    }

    double dinero = calcularDinero(energia);

    double numerador = sumVVP - (sumVV * sumP / cantidad);
    double denomVV = sumVV2 - (sumVV * sumVV / cantidad);
    double denomP = sumP2 - (sumP * sumP / cantidad);
    double correlacion = 0.0;
    if (denomVV > 0.0 && denomP > 0.0)
    {
        correlacion = numerador / std::sqrt(denomVV * denomP);
    }

    std::ofstream reporte(nombreArchivoReporte);
    if (!reporte)
    {
        return false;
    }

    reporte << "Cantidad de muestras: " << cantidad << "\n";
    reporte << "Media VV: " << mediaVV << "  Max VV: " << maxVV << "  Min VV: " << minVV << "\n";
    reporte << "Media V: " << mediaV << "  Max V: " << maxV << "  Min V: " << minV << "\n";
    reporte << "Media I: " << mediaI << "  Max I: " << maxI << "  Min I: " << minI << "\n";
    reporte << "Media P: " << mediaP << "  Max P: " << maxP << "  Min P: " << minP << "\n";
    reporte << "Energia (kWh): " << energia << "\n";
    reporte << "Dinero equivalente: " << dinero << "\n";
    reporte << "Correlacion VV-P: " << correlacion << "\n";
    reporte << "Cortes (P < 10): " << cortes << "\n";

    return true;
}
