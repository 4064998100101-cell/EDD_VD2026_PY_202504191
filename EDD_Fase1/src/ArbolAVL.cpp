#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

struct ObraEvaluada {
    string idObra;
    string nombre;
    string correo;
    string estado;

    ObraEvaluada() {}
    ObraEvaluada(const string& id, const string& nom, const string& est, const string& mail = "")
        : idObra(id), nombre(nom), correo(mail), estado(est) {}
};

class NodoAVL {
public:
    ObraEvaluada dato;
    NodoAVL* izq;
    NodoAVL* der;
    int altura;

    explicit NodoAVL(const ObraEvaluada& d)
        : dato(d), izq(nullptr), der(nullptr), altura(1) {}
};

class ArbolAVLBitacora {
private:
    NodoAVL* raiz;

    int obtenerAltura(NodoAVL* n) const {
        return n == nullptr ? 0 : n->altura;
    }

    int obtenerFE(NodoAVL* n) const {
        if (n == nullptr) return 0;
        return obtenerAltura(n->der) - obtenerAltura(n->izq);
    }

    void actualizarAltura(NodoAVL* n) {
        if (n != nullptr) {
            n->altura = 1 + max(obtenerAltura(n->izq), obtenerAltura(n->der));
        }
    }

    NodoAVL* rotacionDerecha(NodoAVL* y) {
        NodoAVL* x = y->izq;
        NodoAVL* T2 = x->der;
        x->der = y;
        y->izq = T2;
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    NodoAVL* rotacionIzquierda(NodoAVL* x) {
        NodoAVL* y = x->der;
        NodoAVL* T2 = y->izq;
        y->izq = x;
        x->der = T2;
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    NodoAVL* insertarRec(NodoAVL* nodo, const ObraEvaluada& dato) {
        if (nodo == nullptr) {
            return new NodoAVL(dato);
        }

        if (dato.idObra < nodo->dato.idObra) {
            nodo->izq = insertarRec(nodo->izq, dato);
        } else if (dato.idObra > nodo->dato.idObra) {
            nodo->der = insertarRec(nodo->der, dato);
        } else {
            nodo->dato = dato;
            return nodo;
        }

        actualizarAltura(nodo);
        int fe = obtenerFE(nodo);

        if (fe > 1 && dato.idObra < nodo->izq->dato.idObra) {
            return rotacionDerecha(nodo);
        }
        if (fe > 1 && dato.idObra > nodo->izq->dato.idObra) {
            nodo->izq = rotacionIzquierda(nodo->izq);
            return rotacionDerecha(nodo);
        }
        if (fe < -1 && dato.idObra > nodo->der->dato.idObra) {
            return rotacionIzquierda(nodo);
        }
        if (fe < -1 && dato.idObra < nodo->der->dato.idObra) {
            nodo->der = rotacionDerecha(nodo->der);
            return rotacionIzquierda(nodo);
        }

        return nodo;
    }

    void imprimirFila(NodoAVL* n) const {
        cout << "ID: " << n->dato.idObra
             << " | Nombre: " << n->dato.nombre
             << " | Estado: " << n->dato.estado
             << " | FE: " << obtenerFE(n) << endl;
    }

    void preordenRec(NodoAVL* n) const {
        if (n == nullptr) return;
        imprimirFila(n);
        preordenRec(n->izq);
        preordenRec(n->der);
    }

    void inordenRec(NodoAVL* n) const {
        if (n == nullptr) return;
        inordenRec(n->izq);
        imprimirFila(n);
        inordenRec(n->der);
    }

    void postordenRec(NodoAVL* n) const {
        if (n == nullptr) return;
        postordenRec(n->izq);
        postordenRec(n->der);
        imprimirFila(n);
    }

    string escaparJson(const string& texto) const {
        string out;
        for (char c : texto) {
            if (c == '"' || c == '\\') out += '\\';
            if (c == '\n') out += "\\n";
            else if (c == '\r') out += "\\r";
            else out += c;
        }
        return out;
    }

    void agregarItemJson(const ObraEvaluada& d, string& json, bool& primero) const {
        if (!primero) json += ",";
        primero = false;
        string terceraColumna = d.correo.empty() ? d.estado : d.correo;
        json += "{\"id\":\"" + escaparJson(d.idObra) +
                "\",\"nombre\":\"" + escaparJson(d.nombre) +
                "\",\"correo\":\"" + escaparJson(terceraColumna) + "\"}";
    }

    void acumularPreordenJson(NodoAVL* n, string& json, bool& primero) const {
        if (n == nullptr) return;
        agregarItemJson(n->dato, json, primero);
        acumularPreordenJson(n->izq, json, primero);
        acumularPreordenJson(n->der, json, primero);
    }

    void acumularInordenJson(NodoAVL* n, string& json, bool& primero) const {
        if (n == nullptr) return;
        acumularInordenJson(n->izq, json, primero);
        agregarItemJson(n->dato, json, primero);
        acumularInordenJson(n->der, json, primero);
    }

    void acumularPostordenJson(NodoAVL* n, string& json, bool& primero) const {
        if (n == nullptr) return;
        acumularPostordenJson(n->izq, json, primero);
        acumularPostordenJson(n->der, json, primero);
        agregarItemJson(n->dato, json, primero);
    }

    string escaparDot(const string& texto) const {
        string out;
        for (char c : texto) {
            if (c == '"' || c == '\\' || c == '{' || c == '}' || c == '|' || c == '<' || c == '>') {
                out += '\\';
            }
            out += c;
        }
        return out;
    }

    void generarDotRec(NodoAVL* n, ofstream& archivo) const {
        if (n == nullptr) return;

        bool aceptado = (n->dato.estado == "Aceptado" || n->dato.estado == "Aprobado");
        string fill = aceptado ? "#d4edda" : "#f8d7da";
        string border = aceptado ? "#28a745" : "#dc3545";

        archivo << "    \"" << escaparDot(n->dato.idObra) << "\" ["
                << "fillcolor=\"" << fill << "\", color=\"" << border << "\", "
                << "label=\"{"
                << "ID: " << escaparDot(n->dato.idObra) << " | "
                << "Nombre: '" << escaparDot(n->dato.nombre) << "' | "
                << "Estado: " << escaparDot(n->dato.estado) << " | "
                << "FE: " << obtenerFE(n)
                << "}\"];\n";

        if (n->izq != nullptr) {
            archivo << "    \"" << escaparDot(n->dato.idObra) << "\" -> \""
                    << escaparDot(n->izq->dato.idObra) << "\" [label=\"izq\"];\n";
            generarDotRec(n->izq, archivo);
        }
        if (n->der != nullptr) {
            archivo << "    \"" << escaparDot(n->dato.idObra) << "\" -> \""
                    << escaparDot(n->der->dato.idObra) << "\" [label=\"der\"];\n";
            generarDotRec(n->der, archivo);
        }
    }

    void destruirRec(NodoAVL* n) {
        if (n == nullptr) return;
        destruirRec(n->izq);
        destruirRec(n->der);
        delete n;
    }

public:
    ArbolAVLBitacora() : raiz(nullptr) {}
    ~ArbolAVLBitacora() { destruirRec(raiz); }

    bool estaVacio() const { return raiz == nullptr; }

    void insertar(const ObraEvaluada& dato) {
        raiz = insertarRec(raiz, dato);
    }

    void mostrarPreorden() const { preordenRec(raiz); }
    void mostrarInorden() const { inordenRec(raiz); }
    void mostrarPostorden() const { postordenRec(raiz); }

    string obtenerRecorridoJson(const string& tipo) const {
        string items = "[";
        bool primero = true;
        if (tipo == "preorden") {
            acumularPreordenJson(raiz, items, primero);
        } else if (tipo == "postorden") {
            acumularPostordenJson(raiz, items, primero);
        } else {
            acumularInordenJson(raiz, items, primero);
        }
        items += "]";
        return "{\"ok\":true,\"estructura\":\"avl\",\"tipo\":\"" + escaparJson(tipo) + "\",\"items\":" + items + "}";
    }

    void generarGrafico(const string& nombreBase = "avl_bitacora") const {
        if (estaVacio()) {
            cout << "El arbol de la bitacora esta mas vacio que mi alacena" << endl;
            return;
        }
        string rutaDot = nombreBase + ".dot";
        string rutaPng = nombreBase + ".png";

        ofstream archivo(rutaDot);
        archivo << "digraph AVL_Bitacora {\n";
        archivo << "    rankdir=TB;\n";
        archivo << "    node [shape=record, style=filled, fontname=\"Arial\"];\n";
        generarDotRec(raiz, archivo);
        archivo << "}\n";
        archivo.close();

        string cmd = "dot -Tpng \"" + rutaDot + "\" -o \"" + rutaPng + "\"";
        if (system(cmd.c_str()) == 0) {
            cout << "Reporte generado: " << rutaPng << endl;
        } else {
            cout << "Error al ejecutar Nuesto Graphviz" << endl;
        }
    }
};