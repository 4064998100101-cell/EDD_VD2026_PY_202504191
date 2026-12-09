#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iterator>

using namespace std;

// Nota: Requiere que MatrizDispersa este incluida antes en main.cpp

struct NodoObra {
    string idObra;
    string titulo;
    string estado; 
    MatrizDispersa lienzo;
    NodoObra* siguiente;
    NodoObra* anterior;

    NodoObra(const string& id, const string& tit, const string& est = "En Revision")
        : idObra(id), titulo(tit), estado(est), siguiente(nullptr), anterior(nullptr) {}
};

struct NodoArtistaCabecera {
    int idArtista;
    string nombreArtista;
    NodoObra* inicioObras;
    NodoObra* finObras;
    int cantidadObras;
    NodoArtistaCabecera* siguiente;
    NodoArtistaCabecera* anterior;

    NodoArtistaCabecera(int id, const string& nombre)
        : idArtista(id), nombreArtista(nombre),
          inicioObras(nullptr), finObras(nullptr), cantidadObras(0),
          siguiente(nullptr), anterior(nullptr) {}

    ~NodoArtistaCabecera() {
        NodoObra* actual = inicioObras;
        while (actual != nullptr) {
            NodoObra* sig = actual->siguiente;
            delete actual;
            actual = sig;
        }
    }
};

class ListaDeListasCarteras {
private:
    NodoArtistaCabecera* cabeza;
    int totalArtistas;

    string escaparDot(const string& texto) const {
        string out;
        for (char c : texto) {
            if (c == '"' || c == '\\') out += '\\';
            out += c;
        }
        return out;
    }

    string extraerCampoJson(const string& bloque, const string& clave) const {
        string patron = "\"" + clave + "\"";
        size_t pos = bloque.find(patron);
        if (pos == string::npos) return "";
        size_t dosPuntos = bloque.find(':', pos + patron.size());
        if (dosPuntos == string::npos) return "";

        size_t i = dosPuntos + 1;
        while (i < bloque.size() && (bloque[i] == ' ' || bloque[i] == '\t' || bloque[i] == '\n' || bloque[i] == '\r')) {
            i++;
        }
        if (i >= bloque.size()) return "";

        if (bloque[i] == '"') {
            i++;
            string val;
            while (i < bloque.size() && bloque[i] != '"') {
                val += bloque[i];
                i++;
            }
            return val;
        } else {
            string val;
            while (i < bloque.size() && bloque[i] != ',' && bloque[i] != '}' && bloque[i] != '\n' && bloque[i] != '\r') {
                if (bloque[i] != ' ' && bloque[i] != '\t') val += bloque[i];
                i++;
            }
            return val;
        }
    }

public:
    ListaDeListasCarteras() : cabeza(nullptr), totalArtistas(0) {}

    ~ListaDeListasCarteras() {
        if (cabeza == nullptr) return;
        NodoArtistaCabecera* actual = cabeza->siguiente;
        while (actual != cabeza) {
            NodoArtistaCabecera* sig = actual->siguiente;
            delete actual;
            actual = sig;
        }
        delete cabeza;
        cabeza = nullptr;
    }

    bool estaVacia() const { return cabeza == nullptr; }

    NodoArtistaCabecera* registrarArtista(int idArtista, const string& nombreArtista) {
        NodoArtistaCabecera* existente = buscarArtista(idArtista);
        if (existente != nullptr) return existente;

        NodoArtistaCabecera* nuevo = new NodoArtistaCabecera(idArtista, nombreArtista);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cabeza->siguiente = cabeza;
            cabeza->anterior = cabeza;
        } else {
            NodoArtistaCabecera* ultimo = cabeza->anterior;
            ultimo->siguiente = nuevo;
            nuevo->anterior = ultimo;
            nuevo->siguiente = cabeza;
            cabeza->anterior = nuevo;
        }
        totalArtistas++;
        return nuevo;
    }

    NodoArtistaCabecera* buscarArtista(int idArtista) const {
        if (cabeza == nullptr) return nullptr;
        NodoArtistaCabecera* actual = cabeza;
        do {
            if (actual->idArtista == idArtista) return actual;
            actual = actual->siguiente;
        } while (actual != cabeza);
        return nullptr;
    }
    
    NodoArtistaCabecera* buscarArtistaPorObra(const string& idObra) const {
        if (cabeza == nullptr) return nullptr;
        NodoArtistaCabecera* art = cabeza;
        do {
            NodoObra* obra = art->inicioObras;
            while (obra != nullptr) {
                if (obra->idObra == idObra) return art;
                obra = obra->siguiente;
            }
            art = art->siguiente;
        } while (art != cabeza);
        return nullptr;
    }

    NodoObra* agregarObra(int idArtista, const string& nombreArtista,
                          const string& idObra, const string& titulo,
                          const string& estado = "En Revision") {
        NodoArtistaCabecera* artista = registrarArtista(idArtista, nombreArtista);
        NodoObra* nuevaObra = new NodoObra(idObra, titulo, estado);

        if (artista->inicioObras == nullptr) {
            artista->inicioObras = artista->finObras = nuevaObra;
        } else {
            nuevaObra->anterior = artista->finObras;
            artista->finObras->siguiente = nuevaObra;
            artista->finObras = nuevaObra;
        }
        artista->cantidadObras++;
        return nuevaObra;
    }

    NodoObra* buscarObra(const string& idObra) const {
        if (cabeza == nullptr) return nullptr;
        NodoArtistaCabecera* art = cabeza;
        do {
            NodoObra* obra = art->inicioObras;
            while (obra != nullptr) {
                if (obra->idObra == idObra) return obra;
                obra = obra->siguiente;
            }
            art = art->siguiente;
        } while (art != cabeza);
        return nullptr;
    }

    bool actualizarEstadoObra(const string& idObra, const string& nuevoEstado) {
        NodoObra* obra = buscarObra(idObra);
        if (obra == nullptr) return false;
        obra->estado = nuevoEstado;
        return true;
    }

    bool cargarLienzoDesdeJSON(NodoObra* obra, const string& rutaJson) {
        if (obra == nullptr) return false;
        ifstream archivo(rutaJson);
        if (!archivo.is_open()) {
            cout << "No se pudo abrir el archivo de obra: " << rutaJson << endl;
            return false;
        }

        string contenido((istreambuf_iterator<char>(archivo)), istreambuf_iterator<char>());
        archivo.close();

        size_t posPixeles = contenido.find("\"pixeles\"");
        size_t pos = (posPixeles != string::npos) ? posPixeles : 0;
        int cargados = 0;

        while ((pos = contenido.find('{', pos)) != string::npos) {
            size_t fin = contenido.find('}', pos);
            if (fin == string::npos) break;

            string obj = contenido.substr(pos, fin - pos + 1);
            string sFila = extraerCampoJson(obj, "fila");
            string sCol = extraerCampoJson(obj, "columna");
            string color = extraerCampoJson(obj, "color");

            if (!sFila.empty() && !sCol.empty() && !color.empty()) {
                obra->lienzo.insertarPixel(atoi(sFila.c_str()), atoi(sCol.c_str()), color);
                cargados++;
            }
            pos = fin + 1;
        }
        cout << "Pixeles cargados en '" << obra->titulo << "': " << cargados << endl;
        return cargados > 0;
    }

    void generarGrafico(const string& nombreBase = "lista_de_listas") const {
        if (estaVacia()) {
            cout << "La Lista de Listas esta vacia." << endl;
            return;
        }
        string rutaDot = nombreBase + ".dot";
        string rutaPng = nombreBase + ".png";

        ofstream archivo(rutaDot);
        archivo << "digraph ListaDeListas {\n";
        archivo << "    node [shape=box, style=\"rounded,filled\", fontname=\"Arial\"];\n";

        archivo << "    { rank=same;\n";
        NodoArtistaCabecera* art = cabeza;
        int idxArt = 0;
        do {
            archivo << "        art_" << idxArt << " [fillcolor=\"#ffcc66\", label=\"Artista: "
                    << escaparDot(art->nombreArtista) << "\\n(ID: " << art->idArtista << ")\"];\n";
            art = art->siguiente;
            idxArt++;
        } while (art != cabeza);
        archivo << "    }\n";

        art = cabeza;
        idxArt = 0;
        do {
            int sigIdx = (idxArt + 1) % totalArtistas;
            archivo << "    art_" << idxArt << " -> art_" << sigIdx << " [dir=both, color=\"#2b5c8f\"];\n";
            art = art->siguiente;
            idxArt++;
        } while (art != cabeza);

        art = cabeza;
        idxArt = 0;
        do {
            NodoObra* obra = art->inicioObras;
            int idxObra = 0;
            if (obra != nullptr) {
                archivo << "    art_" << idxArt << " -> obra_" << idxArt << "_0 [color=\"#2b5c8f\"];\n";
            }
            while (obra != nullptr) {
                string idNodo = "obra_" + to_string(idxArt) + "_" + to_string(idxObra);
                archivo << "    " << idNodo << " [fillcolor=\"#cde4f7\", label=\"Obra: "
                        << escaparDot(obra->titulo) << "\\nID: " << escaparDot(obra->idObra)
                        << "\\n[" << escaparDot(obra->estado) << "]\"];\n";

                if (obra->siguiente != nullptr) {
                    string idSig = "obra_" + to_string(idxArt) + "_" + to_string(idxObra + 1);
                    archivo << "    " << idNodo << " -> " << idSig << " [dir=both, color=\"#2b5c8f\"];\n";
                }
                obra = obra->siguiente;
                idxObra++;
            }
            art = art->siguiente;
            idxArt++;
        } while (art != cabeza);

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