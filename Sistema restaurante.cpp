#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <iomanip>
#include <cstdlib>

using namespace std;

struct Plato
{
    int codigo;
    char nombre[30];
    float precio;
    int stock;
};

struct Mesa
{
    int codigo;
    int capacidad;
    int estado;
};

struct Reserva
{
    int codigo;
    char cliente[40];
    int cantidad;
    int codigoMesa;
    int dia;
    int mes;
    int anio;
    int hora;
    int minuto;
    int estado;
};

struct Pedido
{
    int codigo;
    int codigoMesa;
    int codigoReserva;
    int dia;
    int mes;
    int anio;
    int codigosPlato[10];
    int cantidades[10];
    float precios[10];
    int numeroItems;
    float total;
};

vector<Plato> platos;
vector<Mesa> mesas;
vector<Reserva> reservas;
vector<Pedido> pedidos;

int opc;
int pos;
int codigo;
int dia,mes,anio;
int hora,minuto;
int cantidad;
float total;
float porcentaje;

void menu();

void gestionarMenu();
void ingresarPlato(Plato &p);
bool validarPlato(const Plato &p,const vector<Plato> &v);
void registrarPlato(const Plato &p,vector<Plato> &v);
void mostrarPlatos(const vector<Plato> &v);
int buscarPlato(int codigo,const vector<Plato> &v);
void modificarPlato(Plato &p);
void eliminarPlato(int pos,vector<Plato> &v);

void gestionarMesas();
void ingresarMesa(Mesa &m);
bool validarMesa(const Mesa &m,const vector<Mesa> &v);
void registrarMesa(const Mesa &m,vector<Mesa> &v);
void mostrarMesas(const vector<Mesa> &v);
int buscarMesa(int codigo,const vector<Mesa> &v);

int main()
{
    menu();
    return 0;
}


void menu()
{
    for(;true;)
    {
        system("cls");
        cout<<"===================================="<<endl;
        cout<<"       RESTAURANTE LA MESA"<<endl;
        cout<<"===================================="<<endl;
        cout<<"1. Gestionar platos"<<endl;
        cout<<"2. Gestionar mesas"<<endl;
        cout<<"3. Gestionar reservas"<<endl;
        cout<<"4. Gestionar pedidos"<<endl;
        cout<<"5. Registrar llegada de cliente"<<endl;
        cout<<"6. Liberar mesa"<<endl;
        cout<<"7. Calcular ingresos diarios"<<endl;
        cout<<"0. Salir"<<endl;
        cout<<"===================================="<<endl;
        cout<<"Ingrese una opcion: ";
        cin>>opc;
        switch(opc)
        {
            case 1:
                gestionarMenu();
                break;

            case 2:
                gestionarMesas();
                break;

            case 3:
                gestionarReservas();
                break;

            case 4:
                //pedidos
                break;

            case 5:
                // Registrar llegada
                break;

            case 6:
                // Liberar mesa
                break;

            case 7:
                // Calcular ingresos diarios
                break;


            case 9:
                system("pause");
                break;

            case 0:
                return;

            default:
                cout<<"Opcion no valida"<<endl;
                system("pause");
        }
    }
}
