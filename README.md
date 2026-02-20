# Motion Detection with OpenCV

Implementación de detección de movimiento usando **Frame Differencing** y **Running Average** en C++ con OpenCV.

## Proyecto

Este proyecto implementa dos técnicas de detección de movimiento:
- **Frame Differencing**: Compara frame actual con un fondo fijo capturado
- **Running Average**: Actualiza el fondo dinámicamente usando promedio móvil

## Requisitos

- OpenCV 4.x
- C++11 o superior
- Cámara web

### Instalación de OpenCV (macOS)
```bash
brew install opencv
```

## Compilación

### Frame Differencing
```bash
g++ -std=c++11 \
camera_differencing.cpp \
-I/usr/local/include/opencv4 \
-L/usr/local/lib \
-lopencv_core \
-lopencv_imgproc \
-lopencv_highgui \
-lopencv_imgcodecs \
-lopencv_videoio \
-lopencv_video \
-o camera_diff
```

### Running Average
```bash
g++ -std=c++11 \
running_average.cpp \
-I/usr/local/include/opencv4 \
-L/usr/local/lib \
-lopencv_core \
-lopencv_imgproc \
-lopencv_highgui \
-lopencv_imgcodecs \
-lopencv_videoio \
-lopencv_video \
-o running_avg
```

## Uso

### Frame Differencing
```bash
./camera_diff
```
- Presiona **'b'** para capturar el fondo
- Presiona **'ESC'** para salir

### Running Average
```bash
./running_avg
```
- Se adapta automáticamente
- Presiona **'ESC'** para salir

## Diferencias entre técnicas

| Característica | Frame Differencing | Running Average |
|---------------|-------------------|-----------------|
| Fondo | Estático (capturado una vez) | Dinámico (se actualiza) |
| Objetos estáticos | Detectados siempre | Desaparecen gradualmente |
| Cambios de luz | Muy sensible | Se adapta automáticamente |
| Velocidad | Más rápido | Ligeramente más lento |

## Autor

Oscar Peñuela - Estudiante de Ingeniería de Sistemas