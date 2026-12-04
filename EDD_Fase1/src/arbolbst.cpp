#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

    template <typename t>
    class ArregloDinamico {
    private:
       T* datos;
       int capacidad;
       int cantidad;

    public:
       ArregloDinamico(): datos(nullptr), capacidad(0), cantidad(0) {}
       ~ArregloDinamico()
       {
        delete[] datos;
       }
       ArregloDinamico(const ArregloDinamico& otro): datos(nullptr),capacidad(0), cantidad(0)
       {
        copiar(otro);
       }

       ArregloDinamico& operator=(const ArregloDinamico& otro){
        if(this != &otro){
            delete[] datos;
            datos=nullptr;
            capacidad=0;
            cantidad=0;
            copiar(otro);

        }
        return *this;


       }
       void agregar(const T& valor)
       {
        if (cantidad==capacidad)
        {
            int nuevaCapacidad =capacidad==0? 4 : capacidad *2;
            T* nuevo=new T[nuevaCapacidad];
            for(int i=0; i<cantidad; i++)
            {
                nuevo[i]=datos[i];
            }
            delete[] datos;
            datos=nuevo;
            capacidad=nuevaCapacidad;
        }
        datos[cantidad]=valor;
        cantidad++;
        
       }
       t& operator[](int posicion){
        return datos[posicion];
       }
       const T& operator[](int posicion)const{
        return datos[posicion];
       }

       int size()const {
        return cantidad;
       }

       bool empty() const{
        return cantidad==0;
       }
       private:

       void copiar(const ArregloDinamico& otro)
       {
        cantidad=otro.cantidad;
        capacidad=otro.cantidad;
        datos=capacidad>0? new T[capacidad]:nullptr;
        for(int i=0; i<cantidad; i++)
        {
            datos[i]=otro.datos[i];
        }
       }

    };
