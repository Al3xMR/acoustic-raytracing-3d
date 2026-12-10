# Acoustic Ray Tracing 3D

Simulador interactivo en C++17 y OpenGL 3.3 Core para modelar y visualizar la propagación acústica omnidireccional mediante trazado de rayos geométricos (*Ray Tracing* especular) dentro de un recinto cerrado.

El motor calcula en tiempo real las intersecciones rayo-plano, las reflexiones especulares en múltiples órdenes, la atenuación energética por absorción de superficie y la respuesta al impulso acumulada en un receptor esférico.

---

## Características principales

- **Propagación omnidireccional:** Discretización esférica configurable desde 12 caras en adelante mediante subdivisión geodésica de un icosaedro y distribución uniforme de Fibonacci.
- **Recinto y escena acústica:** Sala cúbica de $4 \times 4 \times 4\text{ m}$ centrada en el origen con coeficiente de absorción uniforme ($\alpha = 0.33$ por impacto), fuente puntual en $(1.5, 0.0, 1.0)$ y receptor esférico de radio $0.35\text{ m}$ en $(-1.5, 0.0, -1.0)$.
- **Atenuación y recepción temporal:** Cálculo de tiempo de vuelo basado en la velocidad del sonido ($c = 343\text{ m/s}$), acumulación de energía por instante discreto ($e_R[t]$) y conteo exacto de impactos en el receptor.
- **Visualización 3D y HUD integrado:** Cámara orbital controlada por ratón, animación temporal de los frentes de onda, panel de control en pantalla (número de caras, velocidad de reproducción, pausa y reinicio) y ecograma dinámico de energía recibida.

---

## Fundamentos matemáticos

El motor implementa álgebra vectorial tridimensional propia (`Point` y `Vector`) para resolver cada tramo de propagación:

### 1. Intersección rayo–plano
Dado un rayo con origen $P_0$ y dirección unitaria $\vec{V}_i$, y un plano definido por un vértice de referencia $P_{\text{plano}}$ y su vector normal unitario $\vec{n}$ (orientado hacia el interior del recinto):

$$d = \frac{(P_{\text{plano}} - P_0) \cdot \vec{n}}{\vec{V}_i \cdot \vec{n}}$$

Existe intersección válida hacia adelante cuando $\vec{V}_i \cdot \vec{n} < 0$ y $d > 0$. Entre todos los planos candidatos, se selecciona aquel con la menor distancia $d$. El punto de impacto se obtiene mediante:

$$P_i = P_0 + \vec{V}_i \cdot d$$

### 2. Reflexión especular
Al impactar contra una superficie con normal $\vec{n}$, la nueva dirección reflejada $\vec{V}_r$ se calcula invirtiendo la componente normal del vector incidente:

$$\vec{V}_r = \vec{V}_i - 2(\vec{V}_i \cdot \vec{n})\vec{n}$$

### 3. Atenuación energética y tiempo de llegada
Cada rayo parte con energía inicial $E_0 = 1.0$. Tras chocar con una pared de coeficiente de absorción $\alpha$ (por defecto $\alpha = 0.33$), la energía remanente se actualiza según:

$$E_{k+1} = E_k (1 - \alpha)$$

Cuando un segmento de trayectoria pasa a una distancia menor o igual al radio de recepción $R_{\text{rec}}$ respecto al centro $C$ del receptor, se calcula la distancia total recorrida $d_{\text{total}}$ hasta la proyección ortogonal más cercana y se asigna su energía al intervalo temporal correspondiente:

$$t_v = \left\lfloor \frac{d_{\text{total}}}{c \cdot \Delta t} \right\rfloor, \qquad e_R[t_v] \leftarrow e_R[t_v] + E_k$$

---

## Estructura del repositorio

```text
acoustic-raytracing-3d/
├── CMakeLists.txt                  # Configuración multiplataforma de compilación
├── .gitignore                      # Exclusión de binarios y carpetas de build
├── external/
│   └── glad/                       # Cargador de funciones OpenGL 3.3 Core
│       ├── include/
│       │   ├── glad/glad.h
│       │   └── KHR/khrplatform.h
│       └── src/glad.c
├── include/
│   ├── math/
│   │   ├── Point.hpp               # Representación de puntos 3D y operaciones afines
│   │   └── Vector.hpp              # Vectores 3D, producto punto (*), cruz (/) y norma
│   ├── scene/
│   │   ├── Plane.hpp               # Superficies planas, vértices, normal y absorción
│   │   ├── Source.hpp              # Fuente sonora y generación omnidireccional
│   │   ├── Receptor.hpp            # Esfera receptora, conteo de impactos y energía eR[t]
│   │   ├── Reflection.hpp          # Matriz dinámica de trayectorias por rayo y rebote
│   │   └── Room.hpp                # Recinto 3D y algoritmo principal Room::rayTracing()
│   └── render/
│       └── Renderer.hpp            # Motor OpenGL 3.3, cámara orbital y HUD 2D
└── src/
    ├── main.cpp                    # Configuración de la sala 4x4x4 m y bucle principal
    ├── math/
    │   ├── Point.cpp
    │   └── Vector.cpp
    ├── scene/
    │   ├── Plane.cpp
    │   ├── Source.cpp
    │   ├── Receptor.cpp
    │   ├── Reflection.cpp
    │   └── Room.cpp
    └── render/
        └── Renderer.cpp

```

---

## Requisitos y compilación

El proyecto utiliza **C++17**, **CMake ($\ge 3.16$)**, **OpenGL 3.3 Core** y **GLFW 3**.

### Opción A: Windows con MSYS2 (UCRT64 / MINGW64)

1. Abre la terminal **MSYS2 UCRT64** (o **MSYS2 MINGW64**) e instala el compilador, CMake, Ninja y GLFW:
```bash
# Entorno UCRT64
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-glfw

# Entorno MINGW64 (alternativo)
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-glfw

```


2. Ubícate en la raíz del repositorio, configura y compila:
```bash
cmake -S . -B build -G Ninja
cmake --build build

```


3. Ejecuta la aplicación:
```bash
./build/acoustic_raytracing_3d.exe

```



### Opción B: Windows con Visual Studio

1. Instala **Visual Studio 2022** con la carga de trabajo **Desarrollo para el escritorio con C++** (incluye MSVC y CMake).
2. Instala `glfw3` mediante `vcpkg` (o descarga los binarios precompilados de GLFW para Windows y añade su ruta a `CMAKE_PREFIX_PATH`):
```powershell
vcpkg install glfw3:x64-windows

```


3. Configura y compila desde **Developer PowerShell for VS**:
```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/ruta/a/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
.\build\Release\acoustic_raytracing_3d.exe

```



### Opción C: Linux (Ubuntu / Debian / Arch / Fedora)

1. Instala las dependencias de desarrollo de compilación, OpenGL y GLFW:
```bash
# Ubuntu / Debian
sudo apt update
sudo apt install build-essential cmake ninja-build libgl-dev libglfw3-dev

# Fedora
sudo dnf install gcc-c++ cmake ninja-build mesa-libGL-devel glfw-devel

# Arch Linux
sudo pacman -S --needed base-devel cmake ninja mesa glfw

```


2. Compila y ejecuta desde la raíz del proyecto:
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/acoustic_raytracing_3d

```



---

## Controles de la aplicación

| Acción | Control |
| --- | --- |
| **Rotar cámara orbital** | Mantener clic izquierdo y arrastrar fuera del panel |
| **Zoom** | Rueda del ratón |
| **Cambiar caras de emisión (mín. 12)** | Clic en el cuadro numérico del HUD + teclado (`0`–`9`) + `Enter` o botón `APLICAR`, o botones `-` / `+` |
| **Ajustar velocidad de propagación** | Botones `-` / `+` / `1.0X` en el HUD o teclas `Flecha Arriba` / `Flecha Abajo` |
| **Pausar / Reanudar animación** | Botón `PAUSAR` / `REANUDAR` o tecla `Espacio` |
| **Reiniciar frente de onda** | Botón `REINICIAR` o tecla `R` |
| **Salir** | Tecla `Esc` |

