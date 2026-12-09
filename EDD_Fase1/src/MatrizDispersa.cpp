#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct NodoPixel {
    int fila;
    int columna;
    string color;
    NodoPixel* derecha;
    NodoPixel* izquierda;
    NodoPixel* arriba;
    NodoPixel* abajo;

    NodoPixel(int f, int c, const string& col)
        : fila(f), columna(c), color(col), derecha(nullptr), izquierda(nullptr), abajo(nullptr), arriba(nullptr) {}
};

struct Encabezado {
    int indice;
    Encabezado* siguiente;
    Encabezado* anterior;
    NodoPixel* acceso;

    explicit Encabezado(int idx)
        : indice(idx), siguiente(nullptr), anterior(nullptr), acceso(nullptr) {}
};

class ListaEncabezados {
public:
    Encabezado* primero;
    Encabezado* ultimo;

    ListaEncabezados() : primero(nullptr), ultimo(nullptr) {}

    ~ListaEncabezados() {
        Encabezado* actual = primero;
        while (actual != nullptr) {
            Encabezado* sig = actual->siguiente;
            delete actual;
            actual = sig;
        }
    }

    Encabezado* obtenerocrear(int indice) {
        if (primero == nullptr) {
            Encabezado* nuevo = new Encabezado(indice);
            primero = ultimo = nuevo;
            return nuevo;
        }
        Encabezado* actual = primero;
        while (actual != nullptr && actual->indice < indice) {
            actual = actual->siguiente;
        }
        if (actual != nullptr && actual->indice == indice) {
            return actual;
        }
        Encabezado* nuevo = new Encabezado(indice);
        if (actual == primero) {
            nuevo->siguiente = primero;
            primero->anterior = nuevo;
            primero = nuevo;
        } else if (actual == nullptr) {
            nuevo->anterior = ultimo;
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        } else {
            nuevo->anterior = actual->anterior;
            nuevo->siguiente = actual;
            actual->anterior->siguiente = nuevo;
            actual->anterior = nuevo;
        }
        return nuevo;
    }

    Encabezado* buscar(int indice) const {
        Encabezado* actual = primero;
        while (actual != nullptr) {
            if (actual->indice == indice) return actual;
            actual = actual->siguiente;
        }
        return nullptr;
    }
};

class MatrizDispersa {
private:
    ListaEncabezados filas;
    ListaEncabezados columnas;
    int totalpixeles;

    void Limpiar() {
        Encabezado* fAct = filas.primero;
        while (fAct != nullptr) {
            NodoPixel* pAct = fAct->acceso;
            while (pAct != nullptr) {
                NodoPixel* pSig = pAct->derecha;
                delete pAct;
                pAct = pSig;
            }
            fAct = fAct->siguiente;
        }
        totalpixeles = 0;
    }

public:
    MatrizDispersa() : totalpixeles(0) {}
    ~MatrizDispersa() { Limpiar(); }

    void insertarPixel(int fila, int columna, const string& color) {
        if (fila < 0 || columna < 0) {
            return;
        }
        Encabezado* encFila = filas.obtenerocrear(fila);
        Encabezado* encCol = columnas.obtenerocrear(columna);
        (void)encCol;

        NodoPixel* actual = encFila->acceso;
        while (actual != nullptr) {
            if (actual->columna == columna) {
                actual->color = color;
                return;
            }
            actual = actual->derecha;
        }

        NodoPixel* nuevo = new NodoPixel(fila, columna, color);
        totalpixeles++;

        if (encFila->acceso == nullptr) {
            encFila->acceso = nuevo;
        } else if (columna < encFila->acceso->columna) {
            nuevo->derecha = encFila->acceso;
            encFila->acceso->izquierda = nuevo;
            encFila->acceso = nuevo;
        } else {
            NodoPixel* temp = encFila->acceso;
            while (temp->derecha != nullptr && temp->derecha->columna < columna) {
                temp = temp->derecha;
            }
            nuevo->derecha = temp->derecha;
            if (temp->derecha != nullptr) {
                temp->derecha->izquierda = nuevo;
            }
            nuevo->izquierda = temp;
            temp->derecha = nuevo;
        }
    }

    string obtenerColor(int fila, int columna) const {
        Encabezado* encFila = filas.buscar(fila);
        if (encFila == nullptr) {
            return "";
        }
        NodoPixel* actual = encFila->acceso;
        while (actual != nullptr) {
            if (actual->columna == columna) {
                return actual->color;
            }
            if (actual->columna > columna) {
                break;
            }
            actual = actual->derecha;
        }
        return "";
    }

    int getTotalPixeles() const { return totalpixeles; }

    void generarGrafico(const string& nombreBase = "matriz_dispersa") const {
        if (filas.ultimo == nullptr || columnas.ultimo == nullptr) {
            cout << "La matriz dispersa esta vacia" << endl;
            return;
        }

        int maxFila = filas.ultimo->indice;
        int maxColumna = columnas.ultimo->indice;

        string rutaDot = nombreBase + ".dot";
        string rutaPng = nombreBase + ".png";

        ofstream archivo(rutaDot);
        archivo << "digraph MatrizDispersa {\n";
        archivo << "    node [shape=box, width=0.45, height=0.45, fixedsize=true, style=filled, fontname=\"Arial\", fontsize=9];\n";
        archivo << "    edge [dir=both, arrowsize=0.5, color=\"#666666\"];\n";

        archivo << "    { rank=same;\n";
        archivo << "        root [label=\"root\", fillcolor=\"#e0e0e0\"];\n";

        for (int c = 0; c <= maxColumna; c++) {
            archivo << "        col_" << c << " [label=\"" << c << "\", fillcolor=\"#f5f5f5\"];\n";
        }
        archivo << "    }\n";

        if (maxColumna >= 0) {
            archivo << "    root -> col_0;\n";
            for (int c = 0; c < maxColumna; c++) {
                archivo << "    col_" << c << " -> col_" << (c + 1) << ";\n";
            }
        }

        for (int f = 0; f <= maxFila; f++) {
            archivo << "    { rank=same;\n";
            archivo << "        fila_" << f << " [label=\"" << f << "\", fillcolor=\"#f5f5f5\"];\n";
            for (int c = 0; c <= maxColumna; c++) {
                string color = obtenerColor(f, c);
                string fill = color.empty() ? "#ffffff" : color;
                archivo << "        celda_" << f << "_" << c << " [label=\"\", fillcolor=\"" << fill << "\"];\n";
            }
            archivo << "    }\n";

            archivo << "    fila_" << f << " -> celda_" << f << "_0;\n";
            for (int c = 0; c < maxColumna; c++) {
                archivo << "    celda_" << f << "_" << c << " -> celda_" << f << "_" << (c + 1) << ";\n";
            }
        }

        archivo << "    root -> fila_0;\n";
        for (int f = 0; f < maxFila; f++) {
            archivo << "    fila_" << f << " -> fila_" << (f + 1) << ";\n";
        }

        for (int c = 0; c <= maxColumna; c++) {
            archivo << "    col_" << c << " -> celda_0_" << c << ";\n";
            for (int f = 0; f < maxFila; f++) {
                archivo << "    celda_" << f << "_" << c << " -> celda_" << (f + 1) << "_" << c << ";\n";
            }
        }

        archivo << "}\n";
        archivo.close();

        string cmd = "dot -Tpng \"" + rutaDot + "\" -o \"" + rutaPng + "\"";
        if (system(cmd.c_str()) == 0) {
            cout << "Reporte generado: " << rutaPng << endl;
        } else {
            cout << "Error al ejecutar Graphviz (dot)." << endl;
        }
    }
};

class LectorJsonCapas {
private:
    const string& src;
    size_t pos;

    void saltarEspacios() {
        while (pos < src.size() && isspace(static_cast<unsigned char>(src[pos]))) {
            pos++;
        }
    }

    bool esperar(char esperado) {
        saltarEspacios();
        if (pos < src.size() && src[pos] == esperado) {
            pos++;
            return true;
        }
        return false;
    }

    string leerCadena() {
        saltarEspacios();
        if (pos >= src.size() || src[pos] != '"') return "";
        pos++;
        string resultado;
        while (pos < src.size()) {
            char c = src[pos++];
            if (c == '\\' && pos < src.size()) {
                char esc = src[pos++];
                switch (esc) {
                    case '"': resultado.push_back('"'); break;
                    case '\\': resultado.push_back('\\'); break;
                    case '/': resultado.push_back('/'); break;
                    case 'b': resultado.push_back('\b'); break;
                    case 'f': resultado.push_back('\f'); break;
                    case 'n': resultado.push_back('\n'); break;
                    case 'r': resultado.push_back('\r'); break;
                    case 't': resultado.push_back('\t'); break;
                    default: resultado.push_back(esc); break;
                }
            } else if (c == '"') {
                return resultado;
            } else {
                resultado.push_back(c);
            }
        }
        return resultado;
    }

    int leerEntero() {
        saltarEspacios();
        size_t inicio = pos;
        if (pos < src.size() && (src[pos] == '-' || src[pos] == '+')) {
            pos++;
        }
        while (pos < src.size() && isdigit(static_cast<unsigned char>(src[pos]))) {
            pos++;
        }
        if (pos == inicio) return 0;
        return stoi(src.substr(inicio, pos - inicio));
    }

    void saltarValor() {
        saltarEspacios();
        if (pos >= src.size()) return;
        char c = src[pos];
        if (c == '"') {
            leerCadena();
        } else if (c == '{') {
            pos++;
            saltarEspacios();
            if (pos < src.size() && src[pos] == '}') {
                pos++;
                return;
            }
            while (pos < src.size()) {
                leerCadena();
                esperar(':');
                saltarValor();
                saltarEspacios();
                if (pos < src.size() && src[pos] == ',') {
                    pos++;
                } else {
                    esperar('}');
                    break;
                }
            }
        } else if (c == '[') {
            pos++;
            saltarEspacios();
            if (pos < src.size() && src[pos] == ']') {
                pos++;
                return;
            }
            while (pos < src.size()) {
                saltarValor();
                saltarEspacios();
                if (pos < src.size() && src[pos] == ',') {
                    pos++;
                } else {
                    esperar(']');
                    break;
                }
            }
        } else {
            while (pos < src.size() && src[pos] != ',' && src[pos] != '}' && src[pos] != ']' && !isspace(static_cast<unsigned char>(src[pos]))) {
                pos++;
            }
        }
    }

    void parsearPixeles(MatrizDispersa& matriz) {
        if (!esperar('[')) return;
        saltarEspacios();
        if (pos < src.size() && src[pos] == ']') {
            pos++;
            return;
        }
        while (pos < src.size()) {
            if (!esperar('{')) break;
            int fila = 0;
            int columna = 0;
            string color;

            saltarEspacios();
            while (pos < src.size() && src[pos] != '}') {
                string clave = leerCadena();
                esperar(':');
                if (clave == "fila") {
                    fila = leerEntero();
                } else if (clave == "columna") {
                    columna = leerEntero();
                } else if (clave == "color") {
                    color = leerCadena();
                } else {
                    saltarValor();
                }
                saltarEspacios();
                if (pos < src.size() && src[pos] == ',') {
                    pos++;
                    saltarEspacios();
                }
            }
            esperar('}');
            if (!color.empty()) {
                matriz.insertarPixel(fila, columna, color);
            }

            saltarEspacios();
            if (pos < src.size() && src[pos] == ',') {
                pos++;
            } else {
                esperar(']');
                break;
            }
        }
    }

public:
    explicit LectorJsonCapas(const string& contenido) : src(contenido), pos(0) {}

    bool cargarEnMatriz(MatrizDispersa& matriz, int capaObjetivo = -1) {
        if (!esperar('[')) return false;
        saltarEspacios();
        if (pos < src.size() && src[pos] == ']') {
            pos++;
            return true;
        }

        while (pos < src.size()) {
            if (!esperar('{')) break;
            int idCapa = -1;
            size_t inicioPixeles = string::npos;

            while (pos < src.size() && src[pos] != '}') {
                string clave = leerCadena();
                esperar(':');
                if (clave == "id_capa") {
                    idCapa = leerEntero();
                } else if (clave == "pixeles") {
                    saltarEspacios();
                    inicioPixeles = pos;
                    saltarValor();
                } else {
                    saltarValor();
                }
                saltarEspacios();
                if (pos < src.size() && src[pos] == ',') {
                    pos++;
                    saltarEspacios();
                }
            }
            esperar('}');

            if (inicioPixeles != string::npos && (capaObjetivo == -1 || idCapa == capaObjetivo)) {
                size_t respaldo = pos;
                pos = inicioPixeles;
                parsearPixeles(matriz);
                pos = respaldo;
            }

            saltarEspacios();
            if (pos < src.size() && src[pos] == ',') {
                pos++;
            } else {
                esperar(']');
                break;
            }
        }
        return true;
    }
};

