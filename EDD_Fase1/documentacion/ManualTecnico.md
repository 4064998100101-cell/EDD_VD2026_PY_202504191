# Manual Técnico — PixelCanvas Pro (Fase 1)

**Universidad de San Carlos de Guatemala**  
**Facultad de Ingeniería — Escuela de Ciencias y Sistemas**  
**Curso:** Estructuras de Datos (0772) — Vacaciones Segundo Semestre 2026  
**Autor:** Santiago Benjamin Tzoc Ican  
**Carnet:** 202504191  
**Repositorio:** `EDD_VD2026_PY_202504191/EDD_Fase1`

---

## 1. Introducción y Objetivo del Sistema

**PixelCanvas Pro** es una plataforma de gestión, creación y catalogación de arte digital en formato *Pixel Art* desarrollada en **C++** sin utilizar contenedores de la biblioteca estándar (`std::vector`, `std::list`, `std::map`) para el almacenamiento interno de datos.

El sistema integra cuatro estructuras de datos no lineales y compuestas implementadas desde cero mediante punteros y asignación dinámica de memoria, conectadas con una interfaz web servida localmente por un servidor HTTP nativo en C++ y visualización gráfica en tiempo real mediante **Graphviz**.

---

## 2. Arquitectura General del Proyecto

El sistema sigue una arquitectura cliente-servidor local desacoplada en tres capas:

1. **Capa de Estructuras de Datos (`C++17`):**
   - `ArbolBST.cpp`: Gestión jerárquica de usuarios y semáforo de actividad.
   - `ListaDeListas.cpp`: Gestión de carteras de artistas y sus listas de obras.
   - `MatrizDispersa.cpp`: Representación ortogonal por coordenadas de cada lienzo de píxeles.
   - `ArbolAVL.cpp`: Bitácora e historial balanceado de obras evaluadas por el administrador.
2. **Capa de Servidor y API REST (`main.cpp`):**
   - Servidor HTTP implementado sobre sockets (`winsock2` / POSIX) en el puerto `8080`.
   - Expone endpoints JSON (`/api/login`, `/api/usuarios`, `/api/usuarios/eliminar`, `/api/obras`, `/api/obras/evaluar`, `/api/recorridos`, `/api/reportes`) y sirve los archivos estáticos (`index.html`, `styles.css`, `app.js` y reportes `.png`).
   - Incluye un analizador (*parser*) manual de JSON para la carga masiva de usuarios y la importación de capas de píxeles.
3. **Capa de Presentación y Reportes (`HTML/CSS/JS` + `Graphviz`):**
   - Interfaz web con control de acceso por sesión y rol (`Administrador` y `Artista`).
   - Generación dinámica de archivos `.dot` compilados a `.png` mediante `dot -Tpng`.

### Organización de Archivos del Repositorio

```text
EDD_VD2026_PY_202504191/
└── EDD_Fase1/
    ├── backend/
    │   ├── main.cpp
    │   ├── ArbolBST.cpp
    │   ├── ArbolAVL.cpp
    │   ├── ListaDeListas.cpp
    │   └── MatrizDispersa.cpp
    ├── web/
    │   ├── index.html
    │   ├── styles.css
    │   └── app.js
    └── documentación/
        ├── Manual_Tecnico.md
        └── Manual_de_Usuario.md
