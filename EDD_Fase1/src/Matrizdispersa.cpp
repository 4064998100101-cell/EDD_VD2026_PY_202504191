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
            nuevo-> siguiente=primero;
            primero->anterior=nuevo;
            primero=nuevo;
        }else if(actual== nullptr){
            nuevo->anterior=ultimo;
            ultimo->siguiente=nuevo;
            ultimo=nuevo;
        }else{
            nuevo->anterior=actual->anterior;
            nuevo->siguiente=actual;
            actual->anterior->siguiente=nuevo;
            actual->anterior=nuevo;
        }
        return nuevo;
        
    }
    Encabezado* buscar(int indice) const{
        Encabezado* actual=primero;
        while (actual!= nullptr)
        {
            if(actual->indice==indice) return actual;
            actual=actual->siguiente;
        }
        return nullptr;
        
    }
};

class MatrizDispersa{
    private:
    ListaEncabezados filas;
    ListaEncabezados columnas;
    int totalpixeles;

    void Limpiar(){
        Encabezado* fAct=filas.primero;
        while (fAct!= nullptr)
        {
            NodoPixel* pAct=fAct->acceso;
            while (pAct!= nullptr)
            {
                NodoPixel* pSig=pAct->derecha;
                delete pAct;
                pAct=pSig;
            }
            fAct=fAct->siguiente;
            
        }
        totalpixeles=0;
        
    }

    public:
    MatrizDispersa():totalpixeles(0){}
    ~MatrizDispersa(){Limpiar();}
    void insertarPixel(int fila, int columna, const string& color){
        if(fila<0 || columna<0) {
            return;
        }
        Encabezado* encFila=filas.obtenerocrear(fila);
        Encabezado* encCol=columnas.obtenerocrear(columna);

        NodoPixel* actual=encFila->acceso;
        while(actual!= nullptr){
            if(actual->columna ==columna){
                actual->color=color;
                return;
            }
            actual=actual->derecha;
        }
        NodoPixel* nuevo=new NodoPixel(fila, columna, color);
        totalpixeles++;

        if(encFila->acceso==nullptr){
            encFila->acceso=nuevo;
        }else if (columna<encFila->acceso->columna){
            nuevo->derecha=encFila->acceso;
            encFila->acceso->izquierda=nuevo;
            encFila->acceso=nuevo;
        }else{
            NodoPixel* temp=encFila->acceso;
            while(temp->derecha != nullptr && temp->derecha->columna < columna){
                temp=temp->derecha;
            }
            nuevo->derecha=temp->derecha;
            if(temp->derecha != nullptr){
                temp->derecha->izquierda=nuevo;
            }
            nuevo->izquierda=temp;
            temp->derecha=nuevo;

        }

    }
    string obtenerColor(int fila, int columna) const{
        Encabezado* encFila=filas.buscar(fila);
        if(encFila==nullptr)
        {
            return "";
        }
        NodoPixel* actual=encFila->acceso;
        while(actual!= nullptr){
            if(actual->columna==columna)
            {
                return actual->color;
            }
            if(actual->columna> columna)
            {
                break;
            }
            actual=actual->derecha;
        }
        return "";
    }

    int getTotalPixeles() const {return totalpixeles;}
    
    void generarGrafico(const string& nombreBase="matriz_dispersa") const{
       
        if (filas.ultimo==nullptr||columnas.ultimo==nullptr)
        {
            cout<< "La matriz dispersa esta vacia" << endl;
            return;
        }
        
        int maxFila=filas.ultimo->indice;
        int maxColumna=columnas.ultimo->indice;

        string rutaDot =nombreBase +".dot";
        string rutaPng =nombreBase+".png";

        ofstream archivo(rutaDot);
        archivo << "digraph MatrizDispersa {\n";
        archivo << "    node [shape=box, width=0.45, height=0.45, fixedsize=true, style=filled, fontname=\"Arial\", fontsize=9];\n";
        archivo << "    edge [dir=both, arrowsize=0.5, color=\"#666666\"];\n";

        archivo << "    { rank=same;\n";
        archivo << "        root [label=\"root\", fillcolor=\"#e0e0e0\"];\n";

        for(int c=0; c<=maxColumna; c++){
            archivo << "        col_" << c << " [label=\"" << c << "\", fillcolor=\"#f5f5f5\"];\n";
        }

        archivo << "    }\n";
        
        if (maxColumna >= 0) {
            archivo << "    root -> col_0;\n";
            for (int c = 0; c < maxColumna; c++) {
                archivo << "    col_" << c << " -> col_" << (c + 1) << ";\n";
            }
        }

        for(int f=0; f<maxFila; f++){
            archivo << "    { rank=same;\n";
            archivo << "        fila_" << f << " [label=\"" << f << "\", fillcolor=\"#f5f5f5\"];\n";
            for(int c=0; c<=maxColumna; c++){
                string color=obtenerColor(f, c);
                string fill=color.empty()? "#ffffff": color;
                archivo << "        celda_" << f << "_" << c << " [label=\"\", fillcolor=\"" << fill << "\"];\n";

            }
            archivo << "    }\n";

            archivo << "    fila_" << f << " -> celda_" << f << "_0;\n";
            for(int c=0; c<maxColumna; c++){
               archivo << "    celda_" << f << "_" << c << " -> celda_" << f << "_" << (c + 1) << ";\n";
            }
        }

        archivo << "   root-> fila_0;\n";
        for(int f=0; f<maxFila; f++){
            archivo << "    fila_"<< f<< " ->fila_"<< (f+1)<<";\n";
        }

        for( int c=0; c<=maxColumna; c++){
           archivo << "    col_" << c << " -> celda_0_" << c << ";\n";
            for (int f = 0; f < maxFila; f++) {
                archivo << "    celda_" << f << "_" << c << " -> celda_" << (f + 1) << "_" << c << ";\n";
            }
        }

        archivo << "}\n";
        archivo.close();
        
        string cmd = "dot -Tpng \"" + rutaDot + "\" -o \"" + rutaPng + "\"";
        if( system(cmd.c_str())==0){
            cout<< "Reporte generado: "<< rutaPng<< endl;

        }else {
            cout << "Error al ejecutar Graphiviz (dot)."<< endl;
        }
        
    }
};
