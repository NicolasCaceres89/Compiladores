# SlimC: front-end de un compilador para un subconjunto de C

## Qué es

SlimC es el front-end de un compilador para un subconjunto de C, hecho con
Flex y Bison. Hace análisis léxico, sintáctico y semántico, y **no genera
código**. Lee un archivo `.c`, detecta errores de los tres tipos y, al final,
imprime la tabla de símbolos y un resumen.

## Punto de partida

El código de clase ya tenía lo básico: constantes, funciones tipadas, `main`,
variables locales y `printf`. Con eso ya detectaba cuatro errores semánticos:

- identificador no declarado o fuera de ámbito,
- error de aridad en llamadas,
- tipos incompatibles en argumentos,
- redeclaración en el mismo ámbito.

No compilaba por tokens sin declarar y por un `#define` incompleto. A partir
de ahí se construyó todo lo demás.

## Organización

| Archivo | Función |
|---|---|
| `lexer.l` (Flex) | Corta el texto en tokens y reporta errores léxicos |
| `parser.y` (Bison) | Gramática, acciones semánticas, tabla de símbolos, recuperación de errores y salida final |
| `correcto.c` | Caso válido: debe terminar en `ACCEPT` |
| `errores.c` | Caso con los 7 errores semánticos del punto 9 |
| `errores_extra.c` | Caso con errores léxicos y sintácticos mezclados |

## Análisis léxico (`lexer.l`)

- Directivas `#include <lib.h>` y `#define`.
- Palabras reservadas: `int`, `double`, `const`, `main`, `return`, `printf`,
  `if`, `else`, `while`.
- Números enteros y decimales, identificadores y cadenas.
- Operadores relacionales (`== != < <= > >=`) y lógicos (`&& || !`).
- Comentarios `//` y `/* */`, sin alterar el conteo de líneas (`yylineno`).

**Errores léxicos que reporta:**

- carácter no reconocido,
- número mal formado (`12abc`),
- cadena sin cerrar,
- comentario `/*` sin cerrar,
- identificador demasiado largo (más de 63 caracteres).

## Análisis sintáctico (`parser.y`)

- **Preámbulo:** `#include`, `#define` y `const` se mezclan en cualquier orden.
- **Funciones** con parámetros tipados, y `main`.
- **Sentencias:** declaraciones, asignaciones, llamadas a funciones,
  `printf`, `return`, `if / else if / else` y `while`.
- **Expresiones:** precedencia correcta, menos unario, operadores
  relacionales y lógicos.

## Tabla de símbolos

Vive dentro de `parser.y`. Cada símbolo guarda:

| Campo | Contenido |
|---|---|
| Nombre | El identificador |
| Clase | variable, parámetro, función, constante o macro |
| Tipo | `int` o `double` |
| Ámbito | `global` o el nombre de la función dueña |
| Firma | Tipos de los parámetros (para funciones) |

## Análisis semántico

- Variables y funciones no declaradas, con mensaje distinto dentro de
  `if` y `while`.
- Aridad y tipo de los argumentos en llamadas.
- Redeclaraciones, con mensaje especial para macros duplicadas.
- Protección de constantes y macros contra reasignación.
- Tipo de retorno de las funciones.
- Tipos en asignaciones: no se admite `double` a `int`.
- Uso incorrecto, como tratar una función como variable.

## Manejo de errores

- Los errores semánticos salen como `Error semántico en línea N: ...`.
- Los sintácticos se traducen al español y se recuperan con el token `error`
  y `yyerrok`, así que el análisis no se detiene en el primer fallo.
- Hay un contador separado para errores léxicos, sintácticos y semánticos.
- Al final se imprime la tabla de símbolos y el resumen con el resultado:
  `ACCEPT` o `REJECT`.

## Resultados

- `correcto.c` termina en **ACCEPT** con 0 errores.
- `errores.c` reporta los **7 errores** del punto 9, con el texto y el número
  de línea exactos.
- `errores_extra.c` se analiza completo, con errores léxicos y sintácticos
  en una sola corrida.

## Cómo compilar y probar

```
bison -d parser.y
flex lexer.l
gcc lex.yy.c parser.tab.c -o compiler
./compiler correcto.c
./compiler errores.c
```

## Decisiones de diseño

- `return` es una sentencia normal, por lo que puede ir dentro de un `if`.
- Se agregaron llamadas como sentencia, `else if` y menos unario.
- Se quitó la traza `E1 | renglon...` y se renombró `error()` a
  `error_sem()` para que no se confunda con `yyerror`.

## Límites conocidos

- Tras un `;` faltante se salta la sentencia siguiente, lo que puede causar
  errores semánticos de más.
- Un carácter inválido puede producir además un error sintáctico en la misma
  línea.
- Un error sintáctico se reporta en la línea del token siguiente al problema.
