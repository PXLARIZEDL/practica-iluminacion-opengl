# Práctica individual: Iluminación en OpenGL

- **Estudiante:** Ricardo Pimentel · Matrícula 2023-3776
- **Materia:** Computación Gráfica I (ISW-411) · UCE Recinto Punta Cana
- **Profesor:** Ing. Richard A. Jiménez Rijo
- **Repositorio:** https://github.com/PXLARIZEDL/practica-iluminacion-opengl

## Partes

| Archivo | Qué hace |
|---|---|
| `parteA.c` | Las líneas sueltas ordenadas y las 4 preguntas respondidas en comentarios |
| `parteB.c` | `initLuz()` completo: esfera y cubo con sombra y punto de brillo |
| `parteC.c` | Pirámide dibujada a mano, una normal por cara, girando con `glutTimerFunc` |

## Compilar

Linux:

```
gcc parteA.c -o parteA -lglut -lGL -lGLU -lm
```

Windows (MSYS2 con freeglut):

```
gcc parteA.c -o parteA.exe -lfreeglut -lopengl32 -lglu32 -lm
```

Para las otras partes se cambia `parteA` por `parteB` o `parteC`.

## Capturas

### Parte A
![Parte A](capturas/parteA.png)

### Parte B
![Parte B](capturas/parteB.png)

### Parte C
![Parte C](capturas/parteC.png)
