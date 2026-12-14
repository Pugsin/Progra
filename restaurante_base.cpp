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
void menu(vector<Plato>& platos, vector<Mesa>& mesas, vector<Reserva>& reservas, vector<Pedido>& pedidos, vector<Movimiento>& bitacora);
void gestionarMenu(vector<Plato>& platos, const vector<Pedido>& pedidos, vector<Movimiento>& bitacora);
void gestionarMesas(vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora);
void gestionarReservas(vector<Reserva>& reservas, const vector<Mesa>& mesas, vector<Movimiento>& bitacora);
void gestionarPedidos(vector<Pedido>& pedidos, vector<Plato>& platos, const vector<Mesa>& mesas, const vector<Reserva>& reservas, vector<Movimiento>& bitacora);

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

// Todos los templates para funciones basicas (no tocar)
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

// ingresando un nuevo plato
void ingresarPlato(Plato& p) 
{
    p.codigo = leerEntero("Codigo del plato: ");
    copiarTexto(p.nombre, 30, leerTexto("Nombre del plato (max. 29 caracteres): ", 29));
    p.precio = leerReal("Precio en Bs.: ");
    p.stock = leerEntero("Stock inicial: ");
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
