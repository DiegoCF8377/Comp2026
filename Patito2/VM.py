max_indices = {
        "local_int": -1,
        "local_float": -1,
        "temp_int": -1,
        "temp_float": -1,
        "global_int": -1,
        "global_float": -1,
        "constant_int": -1,
        "constant_float": -1,
        "constant_string": -1,
    }
#0 nos indica global, > 0 es dentro de una función
contexto = -1

#para debug y documentación, indica los operadores de los cuadruplos
def get_action(val: int):
    match val:
        case 1:
            return "="
        case 2:
            return "+"
        case 3:
            return "-"
        case 4:
            return "*"
        case 5:
            return "/"
        case 6:
            return "NEG"
        case 7:
            return "<"
        case 8:
            return ">"
        case 9:
            return "=="
        case 10:
            return "!="
        case 11:
            return "GOTO"
        case 12:
            return "GOTOF"
        case 13:
            return "GOTOV"
        case 14:
            return "ENDPROC"
        case 15:
            return "RETURN"
        case 16:
            return "ERA"
        case 17:
            return "PARAM"
        case 18:
            return "GOSUB"

        case 19:
            return "READ"
        case 20:
            return "PRINT"
        case _:
            return None
#obtiene la clave del diccionario de memoria y la base
def get_segment(address):

        if 1000 <= address < 2000:
            return "global_int", 1000

        elif 2000 <= address < 3000:
            return "global_float", 2000

        elif 3000 <= address < 4000:
            return "local_int", 3000

        elif 4000 <= address < 5000:
            return "local_float", 4000

        elif 5000 <= address < 6000:
            return "temp_int", 5000

        elif 6000 <= address < 7000:
            return "temp_float", 6000

        elif 7000 <= address < 8000:
            return "constant_int",7000

        elif 8000 <= address < 9000:
            return "constant_float",8000

        elif 9000 <= address < 10000:
            return "constant_string", 9000

        else:
            return "INVALIDO", -1

def initContext():
    global contexto
    keys = list(max_indices.keys())[0:4]
    for i in keys:
        memoria[i].append([])


    
    for i in range(len(max_indices)-5):
        for j in range(max_indices[keys[i]] + 1):
            if ((i+1)%2 == 0): #par
                memoria[keys[i]][contexto+1].append(0.0)
            else: #inpar
                if i+1 ==len(max_indices):memoria[keys[i]].append('')
                else:memoria[keys[i]][contexto+1].append(0)

def reduceContext():
    global contexto
    keys = list(max_indices.keys())[0:4]
    for i in keys:
        memoria[i].pop()

    
    


def leer_cuadruplos(ruta_archivo: str) -> tuple[list[list[int]], dict[str, list]]:
    cuadruplos = []
    en_seccion_cuadruplos = False

    with open(ruta_archivo, "r", encoding="utf-8") as archivo:
        for linea in archivo:
            linea_limpia = linea.strip()
            if linea_limpia.startswith("INDEX") and "OPERATOR" in linea_limpia:
                en_seccion_cuadruplos = True
                continue
            if not en_seccion_cuadruplos or not linea_limpia or linea_limpia.startswith("-"):
                continue

            partes = linea_limpia.split()
            if len(partes) == 5:
                columnas = partes[1:5]
                fila_enteros = []

                for i, valor in enumerate(columnas):
                    if valor == "-":
                        fila_enteros.append(-1)
                    else:
                        try:
                            num = int(valor)
                            fila_enteros.append(num)
                            segmento, base = get_segment(num)
                            if segmento != "INVALIDO":
                                max_indices[segmento] = max(max_indices[segmento], num - base)

                        except ValueError:
                            fila_enteros.append(-1)

                cuadruplos.append(fila_enteros)
    memoria = {}
    keys = list(max_indices.keys())[4:9]
    for i in keys:
        memoria[i] = []
    for i in range(len(max_indices)-5):
        for j in range(max_indices[keys[i]] + 1):
            if ((i+1)%2 == 0): #par
                memoria[keys[i]].append(0.0)
            else: #inpar
                if i+1 ==len(max_indices):memoria[keys[i]].append('')
                else:memoria[keys[i]].append(0)
    
    keys = list(max_indices.keys())[0:4]
    for i in keys:
        memoria[i] = []
    return cuadruplos, memoria

def imprimir_memoria(memoria: dict[str, list]) -> None:
    for i in memoria:
        print(i, ": ", memoria[i])

def cargar_constantes(ruta_archivo: str, memoria: dict[str, list]) -> None:
    en_seccion_constantes = False

    with open(ruta_archivo, "r", encoding="utf-8") as archivo:
        for linea in archivo:
            linea_limpia = linea.strip()

            # Detectar el inicio de la sección de constantes
            if "ADDRESS" in linea_limpia and "TYPE" in linea_limpia and "VALUE" in linea_limpia:
                en_seccion_constantes = True
                continue

            # Detener la lectura si llegamos a la sección de cuádruplos
            if linea_limpia.startswith("INDEX") and "OPERATOR" in linea_limpia:
                break

            # Ignorar líneas vacías, separadores o lo que esté antes de la tabla
            if not en_seccion_constantes or not linea_limpia or linea_limpia.startswith("-"):
                continue

            # Dividir en máximo 3 partes para conservar espacios dentro de los strings (ej. "test print")
            partes = linea_limpia.split(maxsplit=2)

            if len(partes) == 3:
                direccion = int(partes[0])
                tipo = partes[1]
                valor_str = partes[2].strip()

                segmento, base = get_segment(direccion)
                indice = direccion - base

                # Convertir el valor según su tipo
                if tipo == "INT":
                    valor = int(valor_str)
                elif tipo == "FLOAT":
                    valor = float(valor_str)
                elif tipo == "STRING":
                    valor = valor_str.strip('"')  # Quita las comillas dobles externas
                else:
                    continue

                # Asegurar que el arreglo en memoria tenga el tamaño suficiente
                # (por si existe una constante declarada que no se usó en los cuádruplos)
                if segmento in memoria:
                    if indice >= len(memoria[segmento]):
                        memoria[segmento].extend([0] * (indice - len(memoria[segmento]) + 1))
                    memoria[segmento][indice] = valor

def get_value(dir, cd=0):
    segment, base = get_segment(dir)
    if ( 3000 <= base < 7000): #Usamos contexto solo para locales y temporales
        return memoria[segment][contexto + cd][dir - base]
    else:
        return memoria[segment][dir - base]

def set_value(dir, val, cd=0):
    segment, base = get_segment(dir)
    if ( 3000 <= base < 7000): #Usamos contexto solo para locales y temporales
        memoria[segment][contexto + cd][dir - base] = val
    else:
        memoria[segment][dir - base] = val
    #Nota, ya se realiza una validación de las asignaciones en fases previas de compilacion, 
    
def ejecutar_cuadruplos(quadruplos):
    global contexto
    current = 0
    tot = len(quadruplos)
    retornos = []
    dirs_de_retorno = []
    while current < tot:
        """
        print("Cuadruplo actual ", current)
        print(get_action(quadruplos[current][0]))
        print(quadruplos[current])
        trad = []
        for i in quadruplos[current]:
            if i >999: trad.append(get_value(i))
            else: trad.append(-1)
        print(trad)
        imprimir_memoria(memoria)
        print("")"""
        match quadruplos[current][0]:
            case 11: #goto
                current = quadruplos[current][3]
                continue
            case 12: #gotoF
                if get_value(quadruplos[current][1] ) == 0:
                    current = quadruplos[current][3]
                    continue
            case 13: #gotoV
                if get_value(quadruplos[current][1] ) == 1:
                    current = quadruplos[current][3]
                    continue
            case 19:#READ
                #Se realiza la validacion de tipo porque en compilación no sabemos lo que asignará el usuario
                seg, base = get_segment(quadruplos[current][3])
                idx =  quadruplos[current][3] - base
                valor_esperado = memoria[seg][idx]
                varLeida = input()

                try:
                    if isinstance(valor_esperado, int):
                        # Valida que no tenga punto decimal (ej. evitar que "3.5" pase o falle silenciosamente)
                        varLeida = int(varLeida)
                    elif isinstance(valor_esperado, float):
                        # Si quieres aceptar solo flotantes con punto decimal estricto:
                        if "." not in varLeida:
                            raise ValueError
                        varLeida = float(varLeida)
                    else:
                        raise TypeError("La dirección de memoria no espera un entero ni un flotante.")
                except ValueError:
                    raise TypeError(f"Se esperaba un {type(valor_esperado).__name__}, pero se recibió '{varLeida}'.")

                memoria[seg][idx] = varLeida
            case 20:#PRINT
                print(get_value(quadruplos[current][1] ))
            case 1: #=
                set_value(quadruplos[current][3],get_value(quadruplos[current][1] ) )
            case 2: #+
                set_value(quadruplos[current][3],get_value(quadruplos[current][1] )+get_value(quadruplos[current][2] ) )

            case 3: #-
                set_value(quadruplos[current][3],get_value(quadruplos[current][1] )-get_value(quadruplos[current][2] ) )
            case 4: #*
                set_value(quadruplos[current][3],get_value(quadruplos[current][1] )*get_value(quadruplos[current][2] ) )
            case 5: #/
                set_value(quadruplos[current][3],get_value(quadruplos[current][1] )/get_value(quadruplos[current][2] ) )
            case 6: #NEG
                set_value(quadruplos[current][3],-get_value(quadruplos[current][1] ) )
            case 7: #<
                if get_value(quadruplos[current][1] ) < get_value(quadruplos[current][2] ):
                    set_value(quadruplos[current][3],1 )
                else:
                    set_value(quadruplos[current][3],0 )
            case 8: #>
                if get_value(quadruplos[current][1] ) > get_value(quadruplos[current][2] ):
                    set_value(quadruplos[current][3],1 )
                else:
                    set_value(quadruplos[current][3],0 )
            case 9: #==
                if get_value(quadruplos[current][1] ) == get_value(quadruplos[current][2] ):
                    set_value(quadruplos[current][3],1 )
                else:
                    set_value(quadruplos[current][3],0 )
            case 10: #!=
                if get_value(quadruplos[current][1] ) != get_value(quadruplos[current][2] ):
                    set_value(quadruplos[current][3],1 )
                else:
                    set_value(quadruplos[current][3],0 )

            case 16: #ERA
                 initContext()
            case 17:#PAram
                valor = get_value(quadruplos[current][1])
                set_value(quadruplos[current][3], valor, 1)#estamos en el contexto anterior, tenemos que asignarlo en el nuevo, por eso el 1
            case 18:#GOSU
                retornos.append(current + 1)
                dirs_de_retorno.append(quadruplos[current][3])
                current = quadruplos[current][2]
                contexto += 1
                continue
            case 15:  # RETURN
                valor_retorno = get_value(quadruplos[current][1])
                direccion_destino = dirs_de_retorno.pop()

                set_value(direccion_destino,valor_retorno, - 1)

                current = retornos.pop()

                reduceContext()
                contexto -= 1

                continue
            case 14:#endproc
                current = retornos.pop()
                reduceContext()
                continue

        current += 1
    print("\n Programa Terminado")       


cuadruplos, memoria = leer_cuadruplos("compiler_output.txt")
initContext() #crea la memoria de los temporales y locales
contexto += 1
#imprimir_memoria(memoria)
cargar_constantes("compiler_output.txt", memoria)
#for i in cuadruplos:print(i)
#imprimir_memoria(memoria)
print("\n PROGRAMA")
ejecutar_cuadruplos(cuadruplos)
#imprimir_memoria(memoria)

#./Patito BabyDuckCode.txt