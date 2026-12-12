# Acoustic Ray Tracing 3D

Simulador interactivo en C++17 y OpenGL 3.3 Core para modelar y visualizar la propagación acústica omnidireccional mediante trazado de rayos geométricos (*Ray Tracing* especular) dentro de un recinto cerrado.

El motor calcula en tiempo real las intersecciones rayo-plano y la validación sobre triángulos subdivididos, las reflexiones especulares en múltiples órdenes con identificación del triángulo impactado, la atenuación energética por absorción de superficie y la respuesta al impulso acumulada en un receptor esférico.

---

## Características principales

- **Propagación omnidireccional:** Discretización esférica configurable desde 12 caras en adelante mediante subdivisión geodésica de un icosaedro y distribución uniforme de Fibonacci.
- **Subdivisión de planos en triángulos:** Generación de mallas triangulares a partir de planos cuadrados mediante grilla de $n_d \times n_d$ divisiones ($2 n_d^2$ triángulos por plano), centroide, proyección dominante, constante baricéntrica e identificador único por triángulo.
- **Trazado de rayos con identificación de triángulo:** Validación de intersección dentro de cada triángulo de la superficie impactada y registro del plano, índice local y `ID` único del triángulo en cada rebote.
- **Recinto y escena acústica:** Sala cúbica de $4 \times 4 \times 4\text{ m}$ centrada en el origen con coeficiente de absorción configurable, fuente puntual y receptor esférico con acumulación temporal.
- **Atenuación y recepción temporal:** Cálculo de tiempo de vuelo basado en la velocidad del sonido ($c = 343\text{ m/s}$), acumulación de energía por instante discreto ($e_R[t]$) y conteo exacto de impactos en el receptor.
- **Visualización 3D y HUD integrado:** Cámara orbital controlada por ratón, visualización de la malla triangular y del triángulo impactado en cada rebote alcanzado, animación temporal de los frentes de onda, panel de control en pantalla (número de caras, velocidad de reproducción, pausa y reinicio) y ecograma dinámico de energía recibida.

---

## Fundamentos matemáticos

El motor implementa álgebra vectorial tridimensional propia (`Point` y `Vector`) para resolver la triangulación de planos y cada tramo de propagación:

### 1. Subdivisión de planos cuadrados y geometría triangular
Dado un plano cuadrilátero definido por vértices consecutivos $P_0, P_1, P_2, P_3$, se construyen los vectores de borde $\vec{v}_1 = P_1 - P_0$ y $\vec{v}_2 = P_2 - P_1$ con longitudes $L_1 = \Vert{}\vec{v}_1\Vert{}$ y $L_2 = \Vert{}\vec{v}_2\Vert{}$. Al dividir cada eje en $n_d$ partes iguales con pasos $\Delta s_1 = L_1 / n_d$ y $\Delta s_2 = L_2 / n_d$, se forma una retícula de puntos:

$$G_{i,j} = P_0 + (i\,\Delta s_1)\hat{u}_1 + (j\,\Delta s_2)\hat{u}_2, \qquad i,j \in \{0, 1, \dots, n_d\}$$

donde $\hat{u}_1 = \vec{v}_1 / L_1$ y $\hat{u}_2 = \vec{v}_2 / L_2$. Cada celda $(i,j)$ se divide en dos triángulos con vértices $(G_{i,j}, G_{i+1,j}, G_{i+1,j+1})$ y $(G_{i,j}, G_{i+1,j+1}, G_{i,j+1})$. Para cada triángulo $T$ con vértices $A, B, C$:

- **Centroide:**
  $$\vec{c} = \frac{A + B + C}{3}$$

- **Área:**
  $$\text{Área}(T) = \frac{1}{2}\Vert{}(B - A) \times (C - A)\Vert{}$$

- **Proyección dominante y factor $a_0$:** A partir del vector de área $\vec{w} = (B - A) \times (C - A) = (w_x, w_y, w_z)$, se eligen los componentes cuadrados máximos $(w_x^2, w_y^2, w_z^2)$ para proyectar sobre el plano coordenado más favorable ($YZ$, $XZ$ o $XY$) y calcular la constante de normalización baricéntrica $a_0$ (por ejemplo, en proyección $XY$: $a_0 = \left(x_0(y_1 - y_2) + x_1(y_2 - y_0) + x_2(y_0 - y_1)\right)^{-1}$ cuando el denominador no es nulo).

### 2. Intersección rayo–plano y pertenencia al triángulo
Dado un rayo con origen $P_0$ y dirección unitaria $\vec{V}_i$, y un plano definido por un vértice de referencia $P_{\text{plano}}$ y su vector normal unitario $\vec{n}$:

$$d = \frac{(P_{\text{plano}} - P_0) \cdot \vec{n}}{\vec{V}_i \cdot \vec{n}}$$

Existe intersección hacia adelante cuando $\vec{V}_i \cdot \vec{n} < 0$ y $d > 0$, obteniendo el punto de corte:

$$P_i = P_0 + \vec{V}_i \cdot d$$

Para identificar qué triángulo contiene a $P_i$, se evalúan las coordenadas baricéntricas $(a_1, a_2)$ en la proyección elegida del triángulo; el punto pertenece al triángulo si y solo si:

$$a_1 \ge 0, \qquad a_2 \ge 0, \qquad a_1 + a_2 \le 1$$

Entre todos los impactos válidos en los triángulos de todos los planos, se selecciona el de menor distancia $d$ y se registran el índice de plano, el índice de triángulo y su `ID` único.

### 3. Reflexión especular
Al impactar contra una superficie con normal $\vec{n}$, la nueva dirección reflejada $\vec{V}_r$ se calcula invirtiendo la componente normal del vector incidente:

$$\vec{V}_r = \vec{V}_i - 2(\vec{V}_i \cdot \vec{n})\vec{n}$$

### 4. Atenuación energética y tiempo de llegada
Cada rayo parte con energía inicial $E_0$. Tras chocar con una pared de coeficiente de absorción $\alpha$, la energía remanente se actualiza según:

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
│   │   ├── Plane.hpp               # Superficies planas, subdivisión en triángulos y absorción
│   │   ├── Triangle.hpp            # Triángulo 3D, proyección, centroide y prueba interior
│   │   ├── Source.hpp              # Fuente sonora y generación omnidireccional
│   │   ├── Receptor.hpp            # Esfera receptora, conteo de impactos y energía eR[t]
│   │   ├── Reflection.hpp          # Trayectorias e identificadores de plano/triángulo por rebote
│   │   └── Room.hpp                # Recinto 3D, triangulación y Room::rayTracing()
│   └── render/
│       └── Renderer.hpp            # Motor OpenGL 3.3, cámara orbital y HUD 2D
└── src/
    ├── main.cpp                    # Configuración de la sala 4x4x4 m y bucle principal
    ├── math/
    │   ├── Point.cpp
    │   └── Vector.cpp
    ├── scene/
    │   ├── Plane.cpp
    │   ├── Triangle.cpp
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
