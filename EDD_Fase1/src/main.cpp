#include "ArbolBST.cpp"
#include "MatrizDispersa.cpp"
#include "ListaDeListas.cpp"
#include "ArbolAVL.cpp"

using namespace std;

int main() {
    ArbolUSuariosBST bstUsuarios;
    ListaDeListasCarteras carteras;
    ArbolAVLBitacora avlBitacora;

    // Administrador global segun enunciado
    bstUsuarios.insertar(Usuario(100, "admin_sys", "pixeladmin@pixelart.org", "VD2026", "Administrador", 0));

    // Datos de ejemplo para verificar que las 4 estructuras funcionan juntas
    bstUsuarios.insertar(Usuario(50, "carlos_p", "carlos@pixel.org", "1234", "Artista", 0));
    bstUsuarios.insertar(Usuario(150, "pedro_r", "pedro@pixel.org", "1234", "Artista", 0));

    NodoObra* obra1 = carteras.agregarObra(50, "carlos_p", "ART-010", "Guernica", "En Revision");
// Fila 0 (tallo superior)
obra1->lienzo.insertarPixel(0, 5, "#111111");
obra1->lienzo.insertarPixel(0, 6, "#111111");

// Fila 1 (tallo verde y borde)
obra1->lienzo.insertarPixel(1, 4, "#111111");
obra1->lienzo.insertarPixel(1, 5, "#2E9E36");
obra1->lienzo.insertarPixel(1, 6, "#2E9E36");
obra1->lienzo.insertarPixel(1, 7, "#111111");

// Fila 2
obra1->lienzo.insertarPixel(2, 2, "#111111");
obra1->lienzo.insertarPixel(2, 3, "#111111");
obra1->lienzo.insertarPixel(2, 5, "#2E9E36");
obra1->lienzo.insertarPixel(2, 6, "#111111");
obra1->lienzo.insertarPixel(2, 7, "#111111");
obra1->lienzo.insertarPixel(2, 8, "#111111");

// Fila 3 (borde superior de la calabaza)
obra1->lienzo.insertarPixel(3, 1, "#111111");
obra1->lienzo.insertarPixel(3, 2, "#E87A1E");
obra1->lienzo.insertarPixel(3, 3, "#E87A1E");
obra1->lienzo.insertarPixel(3, 4, "#E87A1E");
obra1->lienzo.insertarPixel(3, 5, "#E87A1E");
obra1->lienzo.insertarPixel(3, 6, "#E87A1E");
obra1->lienzo.insertarPixel(3, 7, "#E87A1E");
obra1->lienzo.insertarPixel(3, 8, "#E87A1E");
obra1->lienzo.insertarPixel(3, 9, "#111111");

// Fila 4
obra1->lienzo.insertarPixel(4, 0, "#111111");
obra1->lienzo.insertarPixel(4, 1, "#E87A1E");
obra1->lienzo.insertarPixel(4, 2, "#E87A1E");
obra1->lienzo.insertarPixel(4, 3, "#E87A1E");
obra1->lienzo.insertarPixel(4, 4, "#E87A1E");
obra1->lienzo.insertarPixel(4, 5, "#E87A1E");
obra1->lienzo.insertarPixel(4, 6, "#E87A1E");
obra1->lienzo.insertarPixel(4, 7, "#E87A1E");
obra1->lienzo.insertarPixel(4, 8, "#E87A1E");
obra1->lienzo.insertarPixel(4, 9, "#E87A1E");
obra1->lienzo.insertarPixel(4, 10, "#111111");

// Fila 5 (ojos y boca)
obra1->lienzo.insertarPixel(5, 0, "#111111");
obra1->lienzo.insertarPixel(5, 1, "#E87A1E");
obra1->lienzo.insertarPixel(5, 2, "#E87A1E");
obra1->lienzo.insertarPixel(5, 3, "#111111");
obra1->lienzo.insertarPixel(5, 4, "#E87A1E");
obra1->lienzo.insertarPixel(5, 5, "#E87A1E");
obra1->lienzo.insertarPixel(5, 6, "#E87A1E");
obra1->lienzo.insertarPixel(5, 7, "#111111");
obra1->lienzo.insertarPixel(5, 8, "#E87A1E");
obra1->lienzo.insertarPixel(5, 9, "#E87A1E");
obra1->lienzo.insertarPixel(5, 10, "#111111");

// Fila 6 (mejillas rosadas, ojos y nariz/boca central)
obra1->lienzo.insertarPixel(6, 0, "#111111");
obra1->lienzo.insertarPixel(6, 1, "#E87A1E");
obra1->lienzo.insertarPixel(6, 2, "#E8A598");
obra1->lienzo.insertarPixel(6, 3, "#111111");
obra1->lienzo.insertarPixel(6, 4, "#E87A1E");
obra1->lienzo.insertarPixel(6, 5, "#111111");
obra1->lienzo.insertarPixel(6, 6, "#E87A1E");
obra1->lienzo.insertarPixel(6, 7, "#111111");
obra1->lienzo.insertarPixel(6, 8, "#E8A598");
obra1->lienzo.insertarPixel(6, 9, "#E87A1E");
obra1->lienzo.insertarPixel(6, 10, "#111111");

// Fila 7
obra1->lienzo.insertarPixel(7, 0, "#111111");
obra1->lienzo.insertarPixel(7, 1, "#E87A1E");
obra1->lienzo.insertarPixel(7, 2, "#E87A1E");
obra1->lienzo.insertarPixel(7, 3, "#E87A1E");
obra1->lienzo.insertarPixel(7, 4, "#E87A1E");
obra1->lienzo.insertarPixel(7, 5, "#E87A1E");
obra1->lienzo.insertarPixel(7, 6, "#E87A1E");
obra1->lienzo.insertarPixel(7, 7, "#E87A1E");
obra1->lienzo.insertarPixel(7, 8, "#E87A1E");
obra1->lienzo.insertarPixel(7, 9, "#E87A1E");
obra1->lienzo.insertarPixel(7, 10, "#111111");

// Fila 8
obra1->lienzo.insertarPixel(8, 0, "#111111");
obra1->lienzo.insertarPixel(8, 1, "#E87A1E");
obra1->lienzo.insertarPixel(8, 2, "#E87A1E");
obra1->lienzo.insertarPixel(8, 3, "#E87A1E");
obra1->lienzo.insertarPixel(8, 4, "#E87A1E");
obra1->lienzo.insertarPixel(8, 5, "#E87A1E");
obra1->lienzo.insertarPixel(8, 6, "#E87A1E");
obra1->lienzo.insertarPixel(8, 7, "#E87A1E");
obra1->lienzo.insertarPixel(8, 8, "#E87A1E");
obra1->lienzo.insertarPixel(8, 9, "#E87A1E");
obra1->lienzo.insertarPixel(8, 10, "#111111");

// Fila 9
obra1->lienzo.insertarPixel(9, 1, "#111111");
obra1->lienzo.insertarPixel(9, 2, "#E87A1E");
obra1->lienzo.insertarPixel(9, 3, "#E87A1E");
obra1->lienzo.insertarPixel(9, 4, "#E87A1E");
obra1->lienzo.insertarPixel(9, 5, "#E87A1E");
obra1->lienzo.insertarPixel(9, 6, "#E87A1E");
obra1->lienzo.insertarPixel(9, 7, "#E87A1E");
obra1->lienzo.insertarPixel(9, 8, "#E87A1E");
obra1->lienzo.insertarPixel(9, 9, "#111111");

// Fila 10 (base inferior)
obra1->lienzo.insertarPixel(10, 2, "#111111");
obra1->lienzo.insertarPixel(10, 3, "#111111");
obra1->lienzo.insertarPixel(10, 4, "#111111");
obra1->lienzo.insertarPixel(10, 5, "#111111");
obra1->lienzo.insertarPixel(10, 6, "#111111");
obra1->lienzo.insertarPixel(10, 7, "#111111");
obra1->lienzo.insertarPixel(10, 8, "#111111");

    NodoObra* obra2 = carteras.agregarObra(50, "carlos_p", "ART-005", "Mona Lisa", "En Revision");
    obra2->lienzo.insertarPixel(0, 0, "#FFD700");

    // Sincronizar conteo de obras en el BST para el semaforo
    if (NodoArtistaCabecera* art = carteras.buscarArtista(50)) {
        bstUsuarios.actualizarCantidadObras(50, art->cantidadObras);
    }

    // Evaluacion del administrador: actualiza estado en Lista de Listas e inserta en AVL
    carteras.actualizarEstadoObra("ART-010", "Aceptado");
    avlBitacora.insertar(ObraEvaluada("ART-010", "Guernica", "Aceptado"));

    carteras.actualizarEstadoObra("ART-005", "Rechazado");
    avlBitacora.insertar(ObraEvaluada("ART-005", "Mona Lisa", "Rechazado"));

    // Generar los 4 reportes Graphviz
    bstUsuarios.generarGrafico("bst_usuarios");
    carteras.generarGrafico("lista_de_listas");
    obra1->lienzo.generarGrafico("matriz_art010");
    avlBitacora.generarGrafico("avl_bitacora");

    return 0;
}