// Actividad 1
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//nodo
struct Nodo
{
    string nombre;
    int numerocapitulos;
    string genero;
    Nodo* siguiente;
    Nodo(string nombre, int numerocapitulos, string genero)
    {
        this-> nombre=nombre;
        this->numerocapitulos=numerocapitulos;
        this-> genero=genero;
        this-> siguiente=nullptr;
    }
};

// Tema: Anime
class listaEnlazada{
    private:
     Nodo* cabeza;

    public:
     listaEnlazada(){
        cabeza=nullptr;
     }
// 1. Insertar datos
     void agregar(string nombre, int numerocapitulos, string genero)
     {
        Nodo* nuevo=new Nodo(nombre, numerocapitulos, genero);
        if (cabeza==nullptr)
        {
            cabeza=nuevo;
        }
        else{
            Nodo* actual=cabeza;
            while(actual-> siguiente!= nullptr){
                actual=actual->siguiente;
            }
            actual->siguiente=nuevo;
        }
        cout << "Anime: "<<nombre<<" AGREGADO"<< endl;

     }

// 2. Eliminar datos
     void eliminar (string nombre){
        if(cabeza==nullptr){
            cout<< "Y vivieron, si vivieron felices por siempre--- ft. Frankie Rivers" << endl;
        return;
        }

        if (cabeza->nombre== nombre)
        {
            Nodo* temp= cabeza;
            cabeza=cabeza->siguiente;
            cout<< "Anime: "<< temp->nombre<< " ELIMINADO" << endl;
            delete temp;
            return;
        }

        Nodo* actual =cabeza;
        while(actual->siguiente != nullptr && actual->siguiente->nombre != nombre)
        {
            actual=actual->siguiente;

        }
        if(actual->siguiente==nullptr)
        {
            cout<< "No se encontro ningun anime con ese nombre";
        }
        else{
            Nodo*temp =actual->siguiente;
            cout<< "Anime: " << temp->nombre <<" ELIMINADO"<< endl;
            actual->siguiente=temp->siguiente;
            delete temp;
        }
     }

// 3. Graficar datos
     void graficaranimes(){

        if(cabeza==nullptr){
            cout<< "La lista esta vacia"<< endl;
            return;
        }


        ofstream archivo("lista.dot");
        archivo << "digraph ListaEnlazada {" << endl;
        archivo << "    rankdir=LR;" << endl;
        archivo << "    node [shape=record, style=filled, fillcolor=\"#eaff06\"];" << endl;

        

        Nodo* actual=cabeza;
        int i=0;
        while(actual!= nullptr)
        {

            string color;
           if (actual->genero=="Shonen")
           {
             color="27E0F5";
           }
           else if(actual->genero== "Romance")
           {
            color="E4F527";
           }
           else if (actual-> genero== "Seinen")
           {
            color="8C8A79";
           }
           else
           {
            color="eaff06";
           }
           
           archivo << "    nodo" << i << " [label=\"{"
                << actual->nombre << " | "
                << actual->numerocapitulos << " capitulos | "
                << actual->genero << " "
                << "}\" ,fillcolor=\"#"<< color << "\"];" << endl;
        actual = actual->siguiente;
        i++;
        }

        for(int j=0; j<i-1; j++)
        {
            archivo << "    nodo" << j << " -> nodo" << j + 1 << ";" << endl; 
        }

        archivo << "}"<< endl;
        archivo.close();

        int resultado = system("dot -Tpng lista.dot -o lista.png");
        if(resultado==0)
        {
            cout <<"Grafico generado: lista.png"<< endl;

        }
        else{
            cout << "Error: No se pudo generar el grafico. Verifica que Graphviz este instalado"<< endl;
        }   
     }

};

int main() {

    listaEnlazada lista;
    int opcion;
    do{
        cout << "+=================================================+"<< endl;
        cout << "\n|          Lista simple enlazada Animes           |"<< endl;
        cout << "+=================================================+"<< endl;
        cout << "1. Agregar Anime o serie"<< endl;
        cout << "2. Graficar lista"<< endl;
        cout << "3. Eliminar Anime o serie" << endl;
        cout << "0. Salir" << endl;
        cin >> opcion;
        if(opcion == 1)
        {
            string nombre, genero;
            int numerocapitulos;
            cout << "Nombre: ";
            cin>> nombre;
            cout << "Cantidad de capitulos: ";
            cin>> numerocapitulos;
            cout << "Genero: ";
            cin>> genero;
            lista.agregar(nombre,numerocapitulos,genero);

        }else if(opcion==2){

            lista.graficaranimes();

        }else if(opcion==3){
            string nombre;
            cout << "Nombre de la serie o anime a eliminar: ";
            cin>> nombre;
            lista.eliminar(nombre);
        }
    }
    while(opcion!=0);
    return 0;
}