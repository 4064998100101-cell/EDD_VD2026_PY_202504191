#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

struct NodoPixel{
    int fila;
    int columna;
    string color;
    NodoPixel* derecha;
    NodoPixel* izquierda;
    NodoPixel* arriba;
    NodoPixel* abajo;

    NodoPixel(int f, int c, const string& col)
    : fila(f), columna(c), color(col), derecha(nullptr), izquierda(nullptr), abajo(nullptr), arriba(nullptr){}
};
struct Encabezado{
    int indice;
    Encabezado* siguiente;
    Encabezado* anterior;
    NodoPixel* acceso;
    explicit Encabezado(int idx)
    : indice(idx), siguiente(nullptr), anterior(nullptr), acceso(nullptr) {}

};

class ListaEncabezados{
    public:
    Encabezado* primero;
    Encabezado* ultimo;
    
    ListaEncabezados(): primero(nullptr), ultimo(nullptr) {}
    ~ ListaEncabezados(){
        Encabezado* actual=primero;
        while (actual!= nullptr)
        {
            Encabezado* sig =actual-> siguiente;
            delete actual;
            actual =sig;
        }
        
    }
    Encabezado* obtenerocrear(int indice){
        if(primero==nullptr){
            Encabezado* nuevo = new Encabezado(indice);
            primero=ultimo=nuevo;
            return nuevo;
        }
        Encabezado* actual=primero;
        while (actual!=nullptr && actual->indice<indice)
        {
            actual=actual->siguiente;
        }
        if(actual!= nullptr && actual->indice==indice){
            return actual;
        }
        Encabezado*nuevo=new Encabezado(indice);
        if(actual==primero){
            // aqui me quedo de momento debido a que se me fue el internet
        }
        
    }
};