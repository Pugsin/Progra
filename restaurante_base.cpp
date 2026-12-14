#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <string>
#include <iomanip>
#include <limits>
#include <ctime>
#include <cmath>
#include <climits>

using namespace std;

struct Plato {
    int codigo;
    char nombre[30];
    float precio;
    int stock;
};

struct Mesa {
    int codigo;
    int capacidad;
    int estado;
};

struct Reserva {
    int codigo;
    char cliente[40];
    int cantidad;
    int mesa;
    int dia, mes, anio;
    int hora, minuto;
    int estado;
};

struct Pedido {
    int codigo;
    int codigoMesa;
    int codigoReserva;
    int dia, mes, anio;
    int codigosPlato[10];
    int cantidades[10];
    float precios[10];
    int numeroItems;
    float total;
};

struct Movimiento {
    int codigo;
    int dia, mes, anio;
    int hora, minuto;
    char tipoOperacion[20];
    char descripcion[60];
};
// estos es el contgrol bro
void menu(vector<Plato>& platos, vector<Mesa>& mesas, vector<Reserva>& reservas,
          vector<Pedido>& pedidos, vector<Movimiento>& bitacora);
void gestionarMenu(vector<Plato>& platos, const vector<Pedido>& pedidos,
                   vector<Movimiento>& bitacora);
void gestionarMesas(vector<Mesa>& mesas, const vector<Reserva>& reservas,
                    vector<Movimiento>& bitacora);
void gestionarReservas(vector<Reserva>& reservas, const vector<Mesa>& mesas,
                       vector<Movimiento>& bitacora);
void gestionarPedidos(vector<Pedido>& pedidos, vector<Plato>& platos,
                      const vector<Mesa>& mesas, const vector<Reserva>& reservas,
                      vector<Movimiento>& bitacora);
// aca osn los pedidos
void ingresarPlato(Plato& p);
void ingresarMesa(Mesa& m);
void ingresarReserva(Reserva& r);
void ingresarPedido(Pedido& p);

// aca es para buscar los pedios y ordenes
bool validarPlato(const Plato& p, const vector<Plato>& v);
bool validarMesa(const Mesa& m, const vector<Mesa>& v);
bool validarFechaHora(int d, int m, int a, int h, int min);
bool mesaDisponible(int codMesa, int pers, int d, int m, int a, int h, int min,
                    const vector<Mesa>& m_vec, const vector<Reserva>& r_vec);
bool validarLlegada(const Reserva& r, int d, int m, int a);
bool validarModificacionReserva(const Reserva& r_nueva, int codOriginal,
                                const vector<Mesa>& m_vec,
                                const vector<Reserva>& r_vec);
bool validarPedido(const Pedido& p, const vector<Plato>& v);
bool platoEnPedidos(int codPlato, const vector<Pedido>& v);
int buscarPlato(int codigo, const vector<Plato>& v);
int buscarMesa(int codigo, const vector<Mesa>& v);
int buscarReserva(int codigo, const vector<Reserva>& v);
//calculos
float calcularTotalRecursivo(const float precios[], const int cantidades[], int n);
float calcularTotalPedido(const Pedido& p);
float calcularIngresos(int d, int m, int a, const vector<Pedido>& v);
int contarMesasOcupadas(const vector<Mesa>& v);
float calcularOcupacion(const vector<Mesa>& v);
// actualizar
void registrarPlato(const Plato& p, vector<Plato>& v);
void modificarPlato(Plato& p);
void reponerStock(int codigo, int cantidad, vector<Plato>& v);
void eliminarPlato(int pos, vector<Plato>& v);
void registrarMesa(const Mesa& m, vector<Mesa>& v);
void registrarReserva(const Reserva& r, vector<Reserva>& v);
void modificarReserva(Reserva& r, const vector<Mesa>& m_vec,
                      const vector<Reserva>& r_vec);
void cancelarReserva(Reserva& r);
void registrarLlegada(Reserva& r, Mesa& m);
void liberarMesa(Mesa& m);
void registrarPedido(const Pedido& p, vector<Pedido>& v);
void descontarStock(const Pedido& p, vector<Plato>& v);

// Prototipos de presentación y archivos
void mostrarPlatos(const vector<Plato>& v);
void mostrarMesas(const vector<Mesa>& v);
void mostrarReservas(const vector<Reserva>& v);
void mostrarReporteIngresos(float total, int d, int m, int a);
void mostrarReporteOcupacion(float porcentaje, int ocupadas, int total);
void mostrarMovimientos(const vector<Movimiento>& v);
void cargarArchivos(vector<Plato>& p, vector<Mesa>& m, vector<Reserva>& r,
                    vector<Pedido>& ped, vector<Movimiento>& bit);
void guardarArchivos(const vector<Plato>& p, const vector<Mesa>& m,
                     const vector<Reserva>& r, const vector<Pedido>& ped,
                     const vector<Movimiento>& bit);
void registrarMovimiento(const Movimiento& mov, vector<Movimiento>& bit);

// auxiliares de ingreso y persistencia
int leerEntero(const string& mensaje);
float leerReal(const string& mensaje);
string leerTexto(const string& mensaje, int largoMaximo);
void copiarTexto(char destino[], int capacidad, const string& texto);
int generarCodigo(const vector<Plato>& v);
int generarCodigo(const vector<Mesa>& v);
int generarCodigo(const vector<Reserva>& v);
int generarCodigo(const vector<Pedido>& v);
int generarCodigo(const vector<Movimiento>& v);
void registrarOperacion(vector<Movimiento>& bitacora, const char tipo[],
                        const string& descripcion);
void leerFecha(int& dia, int& mes, int& anio);
void capturarFechaActual(int& dia, int& mes, int& anio, int& hora, int& minuto);
string textoEstadoReserva(int estado);

template <typename T>
void cargarVector(const char nombreArchivo[], vector<T>& datos) {
    ifstream archivo(nombreArchivo, ios::binary);
    if (!archivo) return;

    T registro;
    while (archivo.read(reinterpret_cast<char*>(&registro), sizeof(T))) {
        datos.push_back(registro);
    }
    archivo.close();
}

template <typename T>
bool guardarVector(const char nombreArchivo[], const vector<T>& datos) {
    ofstream archivo(nombreArchivo, ios::binary | ios::out | ios::trunc);
    if (!archivo) return false;

    for (size_t i = 0; i < datos.size(); i++) {
        archivo.write(reinterpret_cast<const char*>(&datos[i]), sizeof(T));
        if (!archivo) return false;
    }
    archivo.close();
    return true;
}

template <typename T>
int siguienteCodigo(const vector<T>& v) {
    int mayor = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].codigo > mayor) mayor = v[i].codigo;
    if (mayor == INT_MAX) return -1;
    return mayor + 1;
}
