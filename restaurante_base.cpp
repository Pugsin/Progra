//hola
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

// estos es el control
void menu(vector<Plato>& platos, vector<Mesa>& mesas, vector<Reserva>& reservas, vector<Pedido>& pedidos, vector<Movimiento>& bitacora);
void gestionarMenu(vector<Plato>& platos, const vector<Pedido>& pedidos, vector<Movimiento>& bitacora);
void gestionarMesas(vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora);
void gestionarReservas(vector<Reserva>& reservas, const vector<Mesa>& mesas, vector<Movimiento>& bitacora);
void gestionarPedidos(vector<Pedido>& pedidos, vector<Plato>& platos, const vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora);
void inspeccionarArchivosDat();
// aca osn los pedidos
void ingresarPlato(Plato& p);
void ingresarMesa(Mesa& m);
void ingresarReserva(Reserva& r);
void ingresarPedido(Pedido& p);

// aca es para buscar los pedios y ordenes
bool validarPlato(const Plato& p, const vector<Plato>& v);
bool validarMesa(const Mesa& m, const vector<Mesa>& v);
bool validarFechaHora(int d, int m, int a, int h, int min);
bool mesaDisponible(int codMesa, int pers, int d, int m, int a, int h, int min, const vector<Mesa>& m_vec, const vector<Reserva>& r_vec);
bool validarLlegada(const Reserva& r, int d, int m, int a);
bool validarModificacionReserva(const Reserva& r_nueva, int codOriginal, const vector<Mesa>& m_vec,const vector<Reserva>& r_vec);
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
void modificarReserva(Reserva& r, const vector<Mesa>& m_vec, const vector<Reserva>& r_vec);
void cancelarReserva(Reserva& r);
void registrarLlegada(Reserva& r, Mesa& m);
void liberarMesa(Mesa& m);
void registrarPedido(const Pedido& p, vector<Pedido>& v);
void descontarStock(const Pedido& p, vector<Plato>& v);

// Prototipos de presentación y archivos
void mostrarPlatos(const vector<Plato>& v);
void mostrarMesas(const vector<Mesa>& v);
void mostrarReservas(const vector<Reserva>& v);
void mostrarPedidosDetalle(const vector<Pedido>& v);
void mostrarReporteIngresos(float total, int d, int m, int a);
void mostrarReporteOcupacion(float porcentaje, int ocupadas, int total);
void mostrarMovimientos(const vector<Movimiento>& v);
void cargarArchivos(vector<Plato>& p, vector<Mesa>& m, vector<Reserva>& r, vector<Pedido>& ped, vector<Movimiento>& bit);
void guardarArchivos(const vector<Plato>& p, const vector<Mesa>& m, const vector<Reserva>& r, const vector<Pedido>& ped, const vector<Movimiento>& bit);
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
void registrarOperacion(vector<Movimiento>& bitacora, const char tipo[], const string& descripcion);
void leerFecha(int& dia, int& mes, int& anio);
void capturarFechaActual(int& dia, int& mes, int& anio, int& hora, int& minuto);
string textoEstadoReserva(int estado);

// Todos los templates para funciones basicas (no tocar)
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

//main
int main() {
    vector<Plato> platos;
    vector<Mesa> mesas;
    vector<Reserva> reservas;
    vector<Pedido> pedidos;
    vector<Movimiento> bitacora;
    cargarArchivos(platos, mesas, reservas, pedidos, bitacora);
    menu(platos, mesas, reservas, pedidos, bitacora);
    guardarArchivos(platos, mesas, reservas, pedidos, bitacora);
    cout << "\nDatos guardados. Calabaza calabaza, todos para la casa.\n";
    return 0;
}

//main menu
void menu(vector<Plato>& platos, vector<Mesa>& mesas, vector<Reserva>& reservas, vector<Pedido>& pedidos, vector<Movimiento>& bitacora) {
    int opcion;
    do
    {
        cout << "\n========== RESTAURANTE LA MESA ==========" << endl;
        cout << "1. Gestionar platos" << endl;
        cout << "2. Gestionar mesas" << endl;
        cout << "3. Gestionar reservas" << endl;
        cout << "4. Gestionar pedidos" << endl;
        cout << "5. Registrar llegada" << endl;
        cout << "6. Liberar mesa" << endl;
        cout << "7. Ingresos diarios" << endl;
        cout << "8. Reporte de ocupacion" << endl;
        cout << "9. Auditoria / bitacora" << endl;
        cout << "10. Ver contenido de archivos .dat" << endl;
        cout << "0. Guardar y salir" << endl;
        opcion = leerEntero("Seleccione una opcion: ");
        switch (opcion)
        {
        case 1:
            gestionarMenu(platos, pedidos, bitacora);
            break;
        case 2:
            gestionarMesas(mesas, reservas, bitacora);
            break;
        case 3:
            gestionarReservas(reservas, mesas, bitacora);
            break;
        case 4:
            gestionarPedidos(pedidos, platos, mesas, reservas, bitacora);
            break;
        case 5:
        {
            int codigo = leerEntero("Codigo de reserva: ");
            int posReserva = buscarReserva(codigo, reservas);
            int dia, mes, anio, hora, minuto;
            capturarFechaActual(dia, mes, anio, hora, minuto);
            if (posReserva==-1)
            {
                cout << "No existe esa reserva.\n";
                break;
            }
            Reserva& reserva = reservas[posReserva];
            int posMesa = buscarMesa(reserva.mesa, mesas);
            if (!validarLlegada(reserva, dia, mes, anio))
            {
                cout << "La reserva no esta pendiente o no corresponde a el dia de hoy.\n";
            }
            else if (posMesa == -1)
            {
                cout << "La mesa asociada no existe.\n";
            }
            else if (mesas[posMesa].estado != 0)
            {
                cout << "La mesa ya figura como ocupada.\n";
            }
            else
            {
                registrarLlegada(reserva, mesas[posMesa]);
                registrarOperacion(bitacora, "LLEGADA", "Llegada confirmada para reserva " + to_string(codigo));
                cout << "Llegada registrada; mesa marcada como ocupada.\n";
            }
            break;
        }
        case 6:
        {
            int codigo = leerEntero("Codigo de mesa: ");
            int pos = buscarMesa(codigo, mesas);
            if (pos == -1)
            {
                cout << "No existe esa mesa.\n";
            }
            else if (mesas[pos].estado == 0)
            {
                cout << "La mesa ya esta libre.\n";
            } else
            {
                liberarMesa(mesas[pos]);
                registrarOperacion(bitacora, "MESA", "Mesa " + to_string(codigo) + " liberada");
                cout << "Mesa liberada.\n";
            }
            break;
        }
        case 7:
        {
            int dia, mes, anio;
            leerFecha(dia, mes, anio);
            if (!validarFechaHora(dia, mes, anio, 0, 0)) {
                cout << "La fecha ingresada no es valida.\n";
            } else {
                mostrarReporteIngresos(calcularIngresos(dia, mes, anio, pedidos),
                                       dia, mes, anio);
            }
            break;
        }
        case 8:
        {
            int ocupadas = contarMesasOcupadas(mesas);
            mostrarReporteOcupacion(calcularOcupacion(mesas), ocupadas,
                                    static_cast<int>(mesas.size()));
            break;
        }
        case 9:
            mostrarMovimientos(bitacora);
            break;
        case 10:
            inspeccionarArchivosDat();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida, intente de nuevo...\n";
        }
    } while (opcion!=0);
}

//menu gestion platos
void gestionarMenu(vector<Plato>& platos, const vector<Pedido>& pedidos, vector<Movimiento>& bitacora) {
    int opcion;
    do
    {
        cout << "\n--- GESTION DE PLATOS ---\n";
        cout << "1. Registrar plato\n2. Listar platos\n3. Buscar plato\n";
        cout << "4. Modificar nombre/precio\n5. Reponer stock\n";
        cout << "6. Eliminar plato\n0. Volver\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1)
        {
            Plato nuevo = {};
            ingresarPlato(nuevo);
            if (validarPlato(nuevo, platos)) {
                registrarPlato(nuevo, platos);
                registrarOperacion(bitacora, "PLATO",
                                   "Plato registrado: " + string(nuevo.nombre));
                cout << "Plato registrado.\n";
            } else {
                cout << "Registro rechazado: codigo duplicado/no positivo, precio no positivo o stock negativo.\n";
            }
        }
        else if (opcion == 2)
        {
            mostrarPlatos(platos);
        }
        else if (opcion == 3)
        {
            int codigo = leerEntero("Codigo de plato: ");
            int pos = buscarPlato(codigo, platos);
            if (pos == -1) cout << "No se encontro el plato.\n";
            else
            {
                vector<Plato> encontrado(1, platos[pos]);
                mostrarPlatos(encontrado);
            }
        }
        else if (opcion == 4)
        {
            int codigo = leerEntero("Codigo de plato: ");
            int pos = buscarPlato(codigo, platos);
            if (pos == -1) cout << "No se encontro el plato.\n";
            else
            {
                modificarPlato(platos[pos]);
                registrarOperacion(bitacora, "PLATO",
                                   "Plato modificado: " + string(platos[pos].nombre));
                cout << "Datos del plato actualizados.\n";
            }
        }
        else if (opcion == 5)
        {
            int codigo = leerEntero("Codigo de plato: ");
            int pos = buscarPlato(codigo, platos);
            if (pos == -1) cout << "No se encontro el plato.\n";
            else
            {
                int cantidad = leerEntero("Cantidad a reponer (mayor que 0): ");
                if (cantidad <= 0 || platos[pos].stock > INT_MAX - cantidad)
                {
                    cout << "Cantidad no valida o excede el stock maximo.\n";
                }
                else
                {
                    reponerStock(codigo, cantidad, platos);
                    registrarOperacion(bitacora, "STOCK", "Reposicion de " + to_string(cantidad) + " unidades para plato " + to_string(codigo));
                    cout << "Stock actualizado: " << platos[pos].stock << ".\n";
                }
            }
        }
        else if (opcion == 6)
        {
            int codigo = leerEntero("Codigo de plato: ");
            int pos = buscarPlato(codigo, platos);
            if (pos == -1) cout << "No se encontro el plato.\n";
            else if (platoEnPedidos(codigo, pedidos))
                cout << "No se puede eliminar: el plato aparece en pedidos historicos.\n";
            else
            {
                eliminarPlato(pos, platos);
                registrarOperacion(bitacora, "PLATO",
                                   "Plato eliminado, codigo " + to_string(codigo));
                cout << "Plato eliminado.\n";
            }
        }
        else if (opcion != 0)
        {
            cout << "Opcion fuera de rango.\n";
        }
    }
    while (opcion != 0);
}

//menu gestion mesas
void gestionarMesas(vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora)
{
    int opcion;
    do
    {
        cout << "\n--- GESTION DE MESAS ---\n";
        cout << "1. Registrar mesa\n2. Listar mesas\n3. Consultar mesa/estado\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        if (opcion == 1)
        {
            Mesa nueva = {};
            ingresarMesa(nueva);
            if (validarMesa(nueva, mesas))
            {
                registrarMesa(nueva, mesas);
                registrarOperacion(bitacora, "MESA",
                                   "Mesa registrada, codigo " + to_string(nueva.codigo));
                cout << "Mesa registrada como libre.\n";
            }
            else
            {
                cout << "Registro rechazado: codigo duplicado/no positivo o capacidad no positiva.\n";
            }
        }
        else if (opcion == 2)
        {
            mostrarMesas(mesas);
        }
        else if (opcion == 3)
        {
            int codigo = leerEntero("Codigo de mesa: ");
            int pos = buscarMesa(codigo, mesas);
            if (pos == -1) cout << "No se encontro la mesa.\n";
            else
            {
                vector<Mesa> encontrada(1, mesas[pos]);
                mostrarMesas(encontrada);
                int personas = leerEntero("Personas para consultar disponibilidad: ");
                int dia, mes, anio;
                leerFecha(dia, mes, anio);
                int hora = leerEntero("Hora (0 a 23): ");
                int minuto = leerEntero("Minuto (0 a 59): ");
                if (!validarFechaHora(dia, mes, anio, hora, minuto))
                {
                    cout << "Fecha u hora no valida.\n";
                }
                else if (mesaDisponible(codigo, personas, dia, mes, anio, hora, minuto, mesas, reservas))
                {
                    cout << "La mesa tiene capacidad y no presenta cruces de reserva en ese horario.\n";
                }
                else
                {
                    cout << "La mesa no esta disponible para esa consulta.\n";
                }
            }
        }
        else if (opcion != 0)
        {
            cout << "Opcion fuera de rango.\n";
        }
    }
    while (opcion != 0);
}

//menu gestion reservas
void gestionarReservas(vector<Reserva>& reservas, const vector<Mesa>& mesas, vector<Movimiento>& bitacora) {
    int opcion;
    do
    {
        cout << "\n--- GESTION DE RESERVAS ---\n";
        cout << "1. Registrar reserva\n2. Listar reservas\n3. Buscar reserva\n";
        cout << "4. Modificar reserva\n5. Cancelar reserva\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        if (opcion == 1)
        {
            int codigo = generarCodigo(reservas);
            if (codigo <= 0)
            {
                cout << "No se puede asignar otro codigo de reserva.\n";
                continue;
            }
            Reserva nueva = {};
            nueva.codigo = codigo;
            ingresarReserva(nueva);
            if (!validarFechaHora(nueva.dia, nueva.mes, nueva.anio, nueva.hora, nueva.minuto))
            {
                cout << "Fecha u hora no valida.\n";
            }
            else if (!mesaDisponible(nueva.mesa, nueva.cantidad, nueva.dia, nueva.mes, nueva.anio, nueva.hora, nueva.minuto, mesas, reservas)) {
                cout << "Reserva rechazada: mesa inexistente, capacidad insuficiente o cruce de horario.\n";
            }
            else
            {
                registrarReserva(nueva, reservas);
                registrarOperacion(bitacora, "RESERVA", "Reserva " + to_string(codigo) + " para " + string(nueva.cliente));
                cout << "Reserva registrada. Codigo asignado: " << codigo << ".\n";
            }
        }
        else if (opcion == 2)
        {
            mostrarReservas(reservas);
        }
        else if (opcion == 3)
        {
            int codigo = leerEntero("Codigo de reserva: ");
            int pos = buscarReserva(codigo, reservas);
            if (pos == -1) cout << "No se encontro la reserva.\n";
            else
            {
                vector<Reserva> encontrada(1, reservas[pos]);
                mostrarReservas(encontrada);
            }
        }
        else if (opcion == 4)
        {
            int codigo = leerEntero("Codigo de reserva: ");
            int pos = buscarReserva(codigo, reservas);
            if (pos == -1) cout << "No se encontro la reserva.\n";
            else if (reservas[pos].estado != 0)
                cout << "Solo se pueden modificar reservas pendientes.\n";
            else
            {
                Reserva modificada = reservas[pos];
                modificarReserva(modificada, mesas, reservas);
                if (validarModificacionReserva(modificada, codigo, mesas, reservas))
                {
                    reservas[pos] = modificada;
                    registrarOperacion(bitacora, "RESERVA", "Reserva modificada, codigo " + to_string(codigo));
                    cout << "Reserva actualizada.\n";
                }
                else
                {
                    cout << "Cambios rechazados: fecha/hora, capacidad o disponibilidad no valida.\n";
                }
            }
        }
        else if (opcion == 5)
        {
            int codigo = leerEntero("Codigo de reserva: ");
            int pos = buscarReserva(codigo, reservas);
            if (pos == -1) cout << "No se encontro la reserva.\n";
            else if (reservas[pos].estado != 0)
                cout << "Solo se pueden cancelar reservas pendientes.\n";
            else
            {
                cancelarReserva(reservas[pos]);
                registrarOperacion(bitacora, "RESERVA", "Reserva cancelada, codigo " + to_string(codigo));
                cout << "Reserva cancelada.\n";
            }
        }
        else if (opcion != 0)
        {
            cout << "Opcion fuera de rango.\n";
        }
    }
    while (opcion != 0);
}

//menu gestion pedidos
void gestionarPedidos(vector<Pedido>& pedidos, vector<Plato>& platos, const vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora) {
    int opcion;
    do
    {
        cout << "\n--- GESTION DE PEDIDOS ---\n";
        cout << "1. Registrar pedido\n2. Listar pedidos\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        if (opcion == 1)
        {
            int codigo = generarCodigo(pedidos);
            if (codigo <= 0)
            {
                cout << "No se puede asignar otro codigo de pedido.\n";
                continue;
            }
            Pedido nuevo = {};
            nuevo.codigo = codigo;
            ingresarPedido(nuevo);
                if (nuevo.numeroItems == 0)
                    {
                        continue;
                    }
            int posMesa = buscarMesa(nuevo.codigoMesa, mesas);
            if (posMesa == -1 || mesas[posMesa].estado != 1)
            {
                cout << "El pedido requiere una mesa existente y ocupada.\n";
                continue;
            }
            if (nuevo.codigoReserva != 0)
            {
                int posReserva = buscarReserva(nuevo.codigoReserva, reservas);
                if (posReserva == -1 || reservas[posReserva].estado != 1 || reservas[posReserva].mesa != nuevo.codigoMesa)
                {
                    cout << "La reserva debe existir, estar atendida y corresponder a la mesa.\n";
                    continue;
                }
            }
            if (!validarPedido(nuevo, platos))
            {
                cout << "Pedido rechazado: revise los codigos, cantidades y stock de todos los platos.\n";
                continue;
            }
            for (int i = 0; i < nuevo.numeroItems; i++)
            {
                int posPlato = buscarPlato(nuevo.codigosPlato[i], platos);
                nuevo.precios[i] = platos[posPlato].precio;
            }
            nuevo.total = calcularTotalPedido(nuevo);
            int horaPedido, minutoPedido;
            capturarFechaActual(nuevo.dia, nuevo.mes, nuevo.anio,
                                horaPedido, minutoPedido);
            // La fecha del pedido se guarda aparte; la hora no forma parte de Pedido.
            descontarStock(nuevo, platos);
            registrarPedido(nuevo, pedidos);
            registrarOperacion(bitacora, "PEDIDO", "Pedido " + to_string(codigo) + " en mesa " + to_string(nuevo.codigoMesa) + ", total Bs. " + to_string(nuevo.total));
            cout << "Pedido registrado. Total: Bs. " << fixed << setprecision(2)
                 << nuevo.total << ".\n";
        }
        else if (opcion == 2)
        {
            if (pedidos.empty())
            {
                cout << "No hay pedidos registrados.\n";
            }
            else
            {
                cout << "\nCODIGO  MESA  RESERVA  FECHA       TOTAL (Bs.)\n";
                for (size_t i = 0; i < pedidos.size(); i++)
                    {
                    cout << left << setw(8) << pedidos[i].codigo
                         << setw(6) << pedidos[i].codigoMesa
                         << setw(9) << pedidos[i].codigoReserva
                         << setfill('0') << setw(2) << pedidos[i].dia << "/"
                         << setw(2) << pedidos[i].mes << "/"
                         << setw(4) << pedidos[i].anio << setfill(' ')
                         << "   " << fixed << setprecision(2) << pedidos[i].total << "\n";
                }
            }
        }
        else if (opcion != 0)
        {
            cout << "Opcion fuera de rango.\n";
        }
    }
    while (opcion != 0);
}
// visor directo de los archivos binarios .dat en disco
void inspeccionarArchivosDat()
{
    int opcion;
    do
    {
        cout << "\n--- VISOR DE ARCHIVOS BINARIOS (.DAT) ---\n";
        cout << "1. Leer platos.dat\n";
        cout << "2. Leer mesas.dat\n";
        cout << "3. Leer reservas.dat\n";
        cout << "4. Leer pedidos.dat\n";
        cout << "5. Leer movimientos.dat\n";
        cout << "6. Ver todos los archivos .dat\n";
        cout << "0. Volver\n";
        opcion = leerEntero("Seleccione archivo a leer: ");

        if (opcion == 1 || opcion == 6)
        {
            vector<Plato> temp;
            cargarVector("platos.dat", temp);
            cout << "\n[ARCHIVO: platos.dat | Registros: " << temp.size() << "]";
            mostrarPlatos(temp);
        }
        if (opcion == 2 || opcion == 6)
        {
            vector<Mesa> temp;
            cargarVector("mesas.dat", temp);
            cout << "\n[ARCHIVO: mesas.dat | Registros: " << temp.size() << "]";
            mostrarMesas(temp);
        }
        if (opcion == 3 || opcion == 6)
        {
            vector<Reserva> temp;
            cargarVector("reservas.dat", temp);
            cout << "\n[ARCHIVO: reservas.dat | Registros: " << temp.size() << "]";
            mostrarReservas(temp);
        }
        if (opcion == 4 || opcion == 6)
        {
            vector<Pedido> temp;
            cargarVector("pedidos.dat", temp);
            cout << "\n[ARCHIVO: pedidos.dat | Registros: " << temp.size() << "]\n";
            if (temp.empty())
            {
                cout << "No hay pedidos registrados.\n";
            }
            else
            {
                cout << "CODIGO  MESA  RESERVA  FECHA       TOTAL (Bs.)\n";
                for (size_t i = 0; i < temp.size(); i++)
                {
                    cout << left << setw(8) << temp[i].codigo
                         << setw(6) << temp[i].codigoMesa
                         << setw(9) << temp[i].codigoReserva
                         << setfill('0') << setw(2) << temp[i].dia << "/"
                         << setw(2) << temp[i].mes << "/"
                         << setw(4) << temp[i].anio << setfill(' ')
                         << "   " << fixed << setprecision(2) << temp[i].total << "\n";
                }
            }
        }
        if (opcion == 5 || opcion == 6)
        {
            vector<Movimiento> temp;
            cargarVector("movimientos.dat", temp);
            cout << "\n[ARCHIVO: movimientos.dat | Registros: " << temp.size() << " | Bytes: " << temp.size() * sizeof(Movimiento) << "]";
            mostrarMovimientos(temp);
        }
        if (opcion < 0 || opcion > 6)
        {
            cout << "Opcion fuera de rango.\n";
        }
    } while (opcion != 0);
}
// ingresando un nuevo plato
void ingresarPlato(Plato& p)
{
    p.codigo = leerEntero("Codigo del plato: ");
    copiarTexto(p.nombre, 30, leerTexto("Nombre del plato (max. 29 caracteres): ", 29));
    p.precio = leerReal("Precio en Bs.: ");
    p.stock = leerEntero("Stock inicial: ");
}

//9ingresar mesa
void ingresarMesa(Mesa& m)
{
    m.codigo = leerEntero("Codigo de mesa: ");
    m.capacidad = leerEntero("Capacidad de personas: ");
    m.estado = 0;
}

//ingresar resrvas
void ingresarReserva(Reserva& r)
{
    copiarTexto(r.cliente, 40, leerTexto("Nombre del cliente (max. 39 caracteres): ", 39));
    r.cantidad = leerEntero("Cantidad de personas: ");
    r.mesa = leerEntero("Codigo de mesa: ");
    leerFecha(r.dia, r.mes, r.anio);
    r.hora = leerEntero("Hora (0 a 23): ");
    r.minuto = leerEntero("Minuto (0 a 59): ");
    r.estado = 0;
}

//ingresar nuevo pedido
void ingresarPedido(Pedido& p)
{
    p.codigoMesa = leerEntero("Codigo de mesa ocupada: ");
    p.codigoReserva = leerEntero("Codigo de reserva (0 si no tiene): ");
    p.numeroItems = leerEntero("Cantidad de platos distintos (1 a 10): ");
    if (p.numeroItems < 1 || p.numeroItems > 10)
    {
        p.numeroItems = 0;
        cout << "La cantidad de items debe estar entre 1 y 10.\n";
        return;
    }
    for (int i = 0; i < p.numeroItems; i++)
    {
        cout << "Item " << i + 1 << ":\n";
        p.codigosPlato[i] = leerEntero("  Codigo de plato: ");
        p.cantidades[i] = leerEntero("  Cantidad: ");
        p.precios[i] = 0.0f;
    }
}

//modulo de validar plato
bool validarPlato(const Plato& p, const vector<Plato>& v)
{
    if (p.codigo <= 0 || !isfinite(p.precio) || p.precio <= 0.0f || p.stock < 0 ||
        p.nombre[0] == '\0') return false;
    return buscarPlato(p.codigo, v) == -1;
}

//modulo de validar mesa
bool validarMesa(const Mesa& m, const vector<Mesa>& v)
{
    return m.codigo > 0 && m.capacidad > 0 && buscarMesa(m.codigo, v) == -1;
}

//modulo validar fecha y hora
bool validarFechaHora(int d, int m, int a, int h, int min)
{
    static const int diasMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (a <= 0 || m < 1 || m > 12 || h < 0 || h > 23 || min < 0 || min > 59)
        return false;
    int maxDia = diasMes[m];
    if (m == 2 && (a % 4 == 0 && (a % 100 != 0 || a % 400 == 0))) maxDia = 29;
        return d >= 1 && d <= maxDia;
}

//validar mesa disponible
bool mesaDisponible(int codMesa, int pers, int d, int m, int a, int h, int min, const vector<Mesa>& m_vec, const vector<Reserva>& r_vec) {
    int posMesa = buscarMesa(codMesa, m_vec);
    if (posMesa == -1 || pers <= 0 || pers > m_vec[posMesa].capacidad || !validarFechaHora(d, m, a, h, min))
        return false;
    int minutosNuevos = h * 60 + min;
    for (size_t i = 0; i < r_vec.size(); i++)
    {
        if (r_vec[i].estado == 0 && r_vec[i].mesa == codMesa && r_vec[i].dia == d && r_vec[i].mes == m && r_vec[i].anio == a)
        {
            int minutosExistentes = r_vec[i].hora * 60 + r_vec[i].minuto;
            int diferencia = minutosNuevos - minutosExistentes;
            if (diferencia < 0) diferencia = -diferencia;
            if (diferencia < 120) return false;
        }
    }
    return true;
}

//modulos de validacion y asi
//validar llegada
bool validarLlegada(const Reserva& r, int d, int m, int a)
{
    return r.estado == 0 && r.dia == d && r.mes == m && r.anio == a;
}

//validar una modificacion en la reserva
bool validarModificacionReserva(const Reserva& r_nueva, int codOriginal, const vector<Mesa>& m_vec, const vector<Reserva>& r_vec)
{
    if (!validarFechaHora(r_nueva.dia, r_nueva.mes, r_nueva.anio, r_nueva.hora, r_nueva.minuto))
        return false;
    int posMesa = buscarMesa(r_nueva.mesa, m_vec);
    if (posMesa == -1 || r_nueva.cantidad <= 0 || r_nueva.cantidad > m_vec[posMesa].capacidad)
        return false;
    for (size_t i = 0; i < r_vec.size(); i++) {
        const Reserva& otra = r_vec[i];
        if (otra.codigo != codOriginal && otra.estado == 0 && otra.mesa == r_nueva.mesa && otra.dia == r_nueva.dia && otra.mes == r_nueva.mes && otra.anio == r_nueva.anio)
        {
            int diferencia = (r_nueva.hora * 60 + r_nueva.minuto) - (otra.hora * 60 + otra.minuto);
            if (diferencia < 0)
                diferencia = -diferencia;
            if (diferencia < 120)
                return false;
        }
    }
    return r_nueva.cliente[0] != '\0';
}

//validar pedidos
bool validarPedido(const Pedido& p, const vector<Plato>& v)
{
    if (p.numeroItems < 1 || p.numeroItems > 10 || p.codigoMesa <= 0 || p.codigoReserva < 0)
        return false;
    for (int i = 0; i < p.numeroItems; i++)
    {
        int pos = buscarPlato(p.codigosPlato[i], v);
        if (pos == -1 || p.cantidades[i] <= 0 || v[pos].stock < p.cantidades[i])
            return false;
        for (int j = 0; j < i; j++)
        {
            if (p.codigosPlato[i] == p.codigosPlato[j])
                return false;
        }
    }
    return true;
}

//modulos para control de platos
bool platoEnPedidos(int codPlato, const vector<Pedido>& v) {
    for (size_t i = 0; i < v.size(); i++)
        for (int j = 0; j < v[i].numeroItems && j < 10; j++)
            if (v[i].codigosPlato[j] == codPlato)
                return true;
    return false;
}

int buscarPlato(int codigo, const vector<Plato>& v)
{
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].codigo == codigo)
            return static_cast<int>(i);
    return -1;
}

int buscarMesa(int codigo, const vector<Mesa>& v)
{
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].codigo == codigo)
            return static_cast<int>(i);
    return -1;
}

int buscarReserva(int codigo, const vector<Reserva>& v)
{
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].codigo == codigo)
            return static_cast<int>(i);
    return -1;
}

float calcularTotalRecursivo(const float precios[], const int cantidades[], int n)
{
    if (n <= 0) return 0.0f;
    return precios[n - 1] * cantidades[n - 1] +
           calcularTotalRecursivo(precios, cantidades, n - 1);
}

float calcularTotalPedido(const Pedido& p)
{
    return calcularTotalRecursivo(p.precios, p.cantidades, p.numeroItems);
}

float calcularIngresos(int d, int m, int a, const vector<Pedido>& v)
{
    float total = 0.0f;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].dia == d && v[i].mes == m && v[i].anio == a)
            total += v[i].total;
    return total;
}

int contarMesasOcupadas(const vector<Mesa>& v)
{
    int ocupadas = 0;
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].estado == 1) ocupadas++;
    return ocupadas;
}

float calcularOcupacion(const vector<Mesa>& v)
{
    if (v.empty())
        return 0.0f;
    return contarMesasOcupadas(v) * 100.0f / static_cast<float>(v.size());
}

void registrarPlato(const Plato& p, vector<Plato>& v)
{
    v.push_back(p);
}

void modificarPlato(Plato& p)
{
    string nombre = leerTexto("Nuevo nombre (max. 29 caracteres): ", 29);
    float precio = leerReal("Nuevo precio en Bs. (mayor que 0): ");
    while (!isfinite(precio) || precio <= 0.0f)
    {
        cout << "El precio debe ser mayor que cero.\n";
        precio = leerReal("Nuevo precio en Bs.: ");
    }
    copiarTexto(p.nombre, 30, nombre);
    p.precio = precio;
}

void reponerStock(int codigo, int cantidad, vector<Plato>& v)
{
    int pos = buscarPlato(codigo, v);
    if (pos != -1 && cantidad > 0 && v[pos].stock <= INT_MAX - cantidad)
        v[pos].stock += cantidad;
}

void eliminarPlato(int pos, vector<Plato>& v)
{
    if (pos >= 0 && pos < static_cast<int>(v.size()))
        v.erase(v.begin() + pos);
}

// registrando la mesa nueva
void registrarMesa(const Mesa& m, vector<Mesa>& v)
{
    v.push_back(m);
}

// agregando la reserva al vector
void registrarReserva(const Reserva& r, vector<Reserva>& v)
{
    v.push_back(r);
}

// aca se modifica la reserva si cumple con todo
void modificarReserva(Reserva& r, const vector<Mesa>& m_vec, const vector<Reserva>& r_vec)
{
    Reserva propuesta = r;
    copiarTexto(propuesta.cliente, 40, leerTexto("Nuevo nombre del cliente (max. 39 caracteres): ", 39));
    propuesta.cantidad = leerEntero("Nueva cantidad de personas: ");
    propuesta.mesa = leerEntero("Nuevo codigo de mesa: ");
    leerFecha(propuesta.dia, propuesta.mes, propuesta.anio);
    propuesta.hora = leerEntero("Nueva hora (0 a 23): ");
    propuesta.minuto = leerEntero("Nuevo minuto (0 a 59): ");

    if (validarModificacionReserva(propuesta, r.codigo, m_vec, r_vec))
    {
        r = propuesta;
    }
    else
    {
        r.cantidad = 0; // si falla lo mandamos en cero para que lo rechace el menu
    }
}

// cancelando reserva
void cancelarReserva(Reserva& r)
{
    r.estado = 2;
}

void registrarLlegada(Reserva& r, Mesa& m) {
    r.estado = 1;
    m.estado = 1;
}

void liberarMesa(Mesa& m) {
    m.estado = 0;
}

void registrarPedido(const Pedido& p, vector<Pedido>& v) {
    v.push_back(p);
}

void descontarStock(const Pedido& p, vector<Plato>& v) {
    for (int i = 0; i < p.numeroItems; i++) {
        int pos = buscarPlato(p.codigosPlato[i], v);
        if (pos != -1) v[pos].stock -= p.cantidades[i];
    }
}

void mostrarPlatos(const vector<Plato>& v) {
    if (v.empty()) {
        cout << "No hay platos registrados.\n";
        return;
    }
    cout << "\nCODIGO  NOMBRE                         PRECIO (Bs.)  STOCK\n";
    for (size_t i = 0; i < v.size(); i++)
        cout << left << setw(8) << v[i].codigo << setw(31) << v[i].nombre
             << right << setw(12) << fixed << setprecision(2) << v[i].precio
             << setw(7) << v[i].stock << "\n";
}

void mostrarMesas(const vector<Mesa>& v) {
    if (v.empty()) {
        cout << "No hay mesas registradas.\n";
        return;
    }
    cout << "\nCODIGO  CAPACIDAD  ESTADO\n";
    for (size_t i = 0; i < v.size(); i++)
        cout << left << setw(8) << v[i].codigo << setw(11) << v[i].capacidad
             << (v[i].estado == 1 ? "Ocupada" : "Libre") << "\n";
}

string textoEstadoReserva(int estado) {
    if (estado == 0) return "Pendiente";
    if (estado == 1) return "Atendida";
    if (estado == 2) return "Cancelada";
    return "Desconocido";
}

void mostrarReservas(const vector<Reserva>& v) {
    if (v.empty()) {
        cout << "No hay reservas registradas.\n";
        return;
    }
    cout << "\nCOD.  CLIENTE                                  PERSONAS MESA FECHA       HORA  ESTADO\n";
    for (size_t i = 0; i < v.size(); i++)
        cout << left << setw(6) << v[i].codigo << setw(42) << v[i].cliente
             << setw(9) << v[i].cantidad << setw(5) << v[i].mesa
             << setfill('0') << setw(2) << v[i].dia << "/" << setw(2) << v[i].mes
             << "/" << setw(4) << v[i].anio << setfill(' ')
             << "  " << setfill('0') << setw(2) << v[i].hora << ":"
             << setw(2) << v[i].minuto << setfill(' ')
             << "  " << textoEstadoReserva(v[i].estado) << "\n";
}

void mostrarReporteIngresos(float total, int d, int m, int a) {
    cout << "\nIngresos del " << setfill('0') << setw(2) << d << "/"
         << setw(2) << m << "/" << setw(4) << a << setfill(' ')
         << ": Bs. " << fixed << setprecision(2) << total << "\n";
}

void mostrarReporteOcupacion(float porcentaje, int ocupadas, int total) {
    cout << "\nMesas ocupadas: " << ocupadas << " de " << total << "\n";
    cout << "Ocupacion: " << fixed << setprecision(2) << porcentaje << "%\n";
}

void mostrarMovimientos(const vector<Movimiento>& v) {
    if (v.empty()) {
        cout << "La bitacora esta vacia.\n";
        return;
    }
    cout << "\nCOD.  FECHA       HORA   TIPO                 DESCRIPCION\n";
    for (size_t i = 0; i < v.size(); i++)
        cout << left << setw(6) << v[i].codigo
             << setfill('0') << setw(2) << v[i].dia << "/" << setw(2) << v[i].mes
             << "/" << setw(4) << v[i].anio << setfill(' ')
             << "  " << setfill('0') << setw(2) << v[i].hora << ":"
             << setw(2) << v[i].minuto << setfill(' ')
             << "  " << left << setw(21) << v[i].tipoOperacion
             << v[i].descripcion << "\n";
}

void cargarArchivos(vector<Plato>& p, vector<Mesa>& m, vector<Reserva>& r,
                    vector<Pedido>& ped, vector<Movimiento>& bit) {
    cargarVector("platos.dat", p);
    cargarVector("mesas.dat", m);
    cargarVector("reservas.dat", r);
    cargarVector("pedidos.dat", ped);
    cargarVector("movimientos.dat", bit);
}

void guardarArchivos(const vector<Plato>& p, const vector<Mesa>& m,
                     const vector<Reserva>& r, const vector<Pedido>& ped,
                     const vector<Movimiento>& bit) {
    bool correcto = true;
    correcto = guardarVector("platos.dat", p) && correcto;
    correcto = guardarVector("mesas.dat", m) && correcto;
    correcto = guardarVector("reservas.dat", r) && correcto;
    correcto = guardarVector("pedidos.dat", ped) && correcto;
    correcto = guardarVector("movimientos.dat", bit) && correcto;
    if (!correcto) cout << "Aviso: hubo un problema al guardar uno o mas archivos.\n";
}

void registrarMovimiento(const Movimiento& mov, vector<Movimiento>& bit) {
    bit.push_back(mov);
    ofstream archivo("movimientos.dat", ios::binary | ios::app);
    if (archivo) {
        archivo.write(reinterpret_cast<const char*>(&mov), sizeof(Movimiento));
        if (!archivo) cout << "Aviso: no se pudo escribir el movimiento en disco.\n";
        archivo.close();
    } else {
        cout << "Aviso: no se pudo abrir movimientos.dat para auditoria.\n";
    }
}

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) return valor;
        cout << "Ingrese un numero entero valido.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float leerReal(const string& mensaje) {
    float valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && isfinite(valor)) return valor;
        cout << "Ingrese un numero valido.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string leerTexto(const string& mensaje, int largoMaximo) {
    string texto;
    do {
        cout << mensaje;
        getline(cin >> ws, texto);
        if (texto.empty()) cout << "El texto no puede estar vacio.\n";
        else if (static_cast<int>(texto.size()) > largoMaximo)
            cout << "El texto supera el maximo de " << largoMaximo << " caracteres.\n";
        else return texto;
    } while (true);
}

void copiarTexto(char destino[], int capacidad, const string& texto) {
    if (capacidad <= 0) return;
    strncpy(destino, texto.c_str(), static_cast<size_t>(capacidad - 1));
    destino[capacidad - 1] = '\0';
}

int generarCodigo(const vector<Plato>& v) { return siguienteCodigo(v); }
int generarCodigo(const vector<Mesa>& v) { return siguienteCodigo(v); }
int generarCodigo(const vector<Reserva>& v) { return siguienteCodigo(v); }
int generarCodigo(const vector<Pedido>& v) { return siguienteCodigo(v); }
int generarCodigo(const vector<Movimiento>& v) { return siguienteCodigo(v); }

void registrarOperacion(vector<Movimiento>& bitacora, const char tipo[],
                        const string& descripcion) {
    Movimiento mov = {};
    mov.codigo = generarCodigo(bitacora);
    if (mov.codigo <= 0) {
        cout << "Aviso: no se pudo asignar codigo a la bitacora.\n";
        return;
    }
    time_t ahora = time(NULL);
    tm* fecha = localtime(&ahora);
    if (fecha != NULL) {
        mov.dia = fecha->tm_mday;
        mov.mes = fecha->tm_mon + 1;
        mov.anio = fecha->tm_year + 1900;
        mov.hora = fecha->tm_hour;
        mov.minuto = fecha->tm_min;
    }
    copiarTexto(mov.tipoOperacion, 20, tipo);
    string resumen = descripcion;
    if (static_cast<int>(resumen.size()) > 59) resumen = resumen.substr(0, 59);
    copiarTexto(mov.descripcion, 60, resumen);
    registrarMovimiento(mov, bitacora);
}

void leerFecha(int& dia, int& mes, int& anio) {
    cout << "Fecha (dia/mes/anio):\n";
    dia = leerEntero("  Dia: ");
    mes = leerEntero("  Mes: ");
    anio = leerEntero("  Anio: ");
}

void capturarFechaActual(int& dia, int& mes, int& anio, int& hora, int& minuto) {
    time_t ahora = time(NULL);
    tm* fecha = localtime(&ahora);
    if (fecha == NULL) {
        dia = mes = anio = hora = minuto = 0;
        return;
    }
    dia = fecha->tm_mday;
    mes = fecha->tm_mon + 1;
    anio = fecha->tm_year + 1900;
    hora = fecha->tm_hour;
    minuto = fecha->tm_min;
}
