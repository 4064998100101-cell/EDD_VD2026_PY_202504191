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

    int obtenerAltura(const NodoAVL* n) const {
        return n == nullptr ? 0 : n->altura;
    }

    int obtenerFE(const NodoAVL* n) const {
        if (n == nullptr) return 0;
        return obtenerAltura(n->der) - obtenerAltura(n->izq);
    }

    void actualizarAltura(NodoAVL* n) {
        if (n != nullptr) {
            int altIzq = obtenerAltura(n->izq);
            int altDer = obtenerAltura(n->der);
            n->altura = 1 + (altIzq > altDer ? altIzq : altDer);
        }
    }

    NodoAVL* rotacionDerecha(NodoAVL* y) {
        if (y == nullptr || y->izq == nullptr) return y;
        NodoAVL* x = y->izq;
        NodoAVL* T2 = x->der;

        x->der = y;
        y->izq = T2;

        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    NodoAVL* rotacionIzquierda(NodoAVL* x) {
        if (x == nullptr || x->der == nullptr) return x;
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
            string correoPreservado = dato.correo.empty() ? nodo->dato.correo : dato.correo;
            nodo->dato = dato;
            nodo->dato.correo = correoPreservado;
            return nodo;
        }

        actualizarAltura(nodo);
        int fe = obtenerFE(nodo);

        // Desbalance hacia la derecha (FE > 1)
        if (fe > 1 && nodo->der != nullptr) {
            if (obtenerFE(nodo->der) < 0) {
                nodo->der = rotacionDerecha(nodo->der);
            }
            return rotacionIzquierda(nodo);
        }

        // Desbalance hacia la izquierda (FE < -1)
        if (fe < -1 && nodo->izq != nullptr) {
            if (obtenerFE(nodo->izq) > 0) {
                nodo->izq = rotacionIzquierda(nodo->izq);
            }
            return rotacionDerecha(nodo);
        }

        return nodo;
    }

    void imprimirFila(const NodoAVL* n) const {
        if (n == nullptr) return;
        cout << "ID: " << n->dato.idObra
             << " | Nombre: " << n->dato.nombre
             << " | Estado: " << n->dato.estado
             << " | FE: " << obtenerFE(n) << endl;
    }

    void preordenRec(const NodoAVL* n) const {
        if (n == nullptr) return;
        imprimirFila(n);
        preordenRec(n->izq);
        preordenRec(n->der);
    }

    void inordenRec(const NodoAVL* n) const {
        if (n == nullptr) return;
        inordenRec(n->izq);
        imprimirFila(n);
        inordenRec(n->der);
    }

    void postordenRec(const NodoAVL* n) const {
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

    void acumularPreordenJson(const NodoAVL* n, string& json, bool& primero) const {
        if (n == nullptr) return;
        agregarItemJson(n->dato, json, primero);
        acumularPreordenJson(n->izq, json, primero);
        acumularPreordenJson(n->der, json, primero);
    }

    void acumularInordenJson(const NodoAVL* n, string& json, bool& primero) const {
        if (n == nullptr) return;
        acumularInordenJson(n->izq, json, primero);
        agregarItemJson(n->dato, json, primero);
        acumularInordenJson(n->der, json, primero);
    }

    void acumularPostordenJson(const NodoAVL* n, string& json, bool& primero) const {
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

    void generarDotRec(const NodoAVL* n, ofstream& archivo) const {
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

    ~ArbolAVLBitacora() {
        destruirRec(raiz);
        raiz = nullptr;
    }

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
            cout << "El arbol de la bitacora esta vacio." << endl;
            return;
        }
        string rutaDot = nombreBase + ".dot";
        string rutaPng = nombreBase + ".png";

        ofstream archivo(rutaDot);
        if (!archivo.is_open()) {
            cout << "No se pudo crear el archivo DOT: " << rutaDot << endl;
            return;
        }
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
            cout << "Error al ejecutar Graphviz ('dot')." << endl;
        }
    }
};