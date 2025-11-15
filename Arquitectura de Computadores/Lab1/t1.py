import random
from prettytable import PrettyTable

def crear_mapa(size,cantidad_naves):
    listaposnaves = []
    lista = []
    for i in range(0,size*2):
        row = []
        for j in range(0,size):
            row.append('?')
        lista.append(row)

    for i in range(0,cantidad_naves):
        cordx = random.randint(0,2*size-1)
        cordy = random.randint(0,size-1)
        tipo = random.randint(0,2)
        tipos = 'XYZ'
        if lista[cordx][cordy] != '?':
            print("Coordenadas de nave", i, "colisionaron con otra nave, no se añade al mapa")
            continue
        else:
            lista[cordx][cordy] = tipos[tipo]
            listaposnaves.append((cordx,cordy))


    return(lista,listaposnaves)

def visualizar_mapa(lista):
    
    tabla = PrettyTable()

    
    tabla.field_names = [''] + list(range(len(lista[0])))

    
    for numberfila, row in enumerate(lista):
        row_data = [numberfila] + row
        tabla.add_row(row_data)

    
    print(tabla)

""""
Entrada: tablero(Matriz), largo(Int)
Retorno: flag(Booleano)
*
Se usa para iterar a la hora de realizar el juego(condicion del while), en caso de retornar Falso, el juego se detiene.
La logica se basa en que se da como completado a menos que se verifique lo contrario, por lo mismo en caso de encontrar una
de las letras en el tablero se le asocia el valor de verdad al retorno y por ende se continua con el juego. 
"""  
def verificar_tabero(tablero,largo):
    
    i=0
    
    while(i<largo*2):

        j=0
    
        while(j<largo):
    
            if((tablero[i][j]=='X') or (tablero[i][j]=='Y') or (tablero[i][j]=='Z')):
                return True
    
            j += 1
    
        i += 1
    
    return False

""""
Entrada: coordenada x (string), coordenada y (string)
Retorno: tupla (int, int)
*
Se encarga de convertir cada coordenada en binario a su valor correspondiente en decimal y retorna 
una tupla de las coordenadas ya convertidas a numero decimal.
""" 
def transformar_binario(binario_x, binario_y):
    
    exponente=len(str(binario_x))-1
    decimal_x=0
    decimal_y=0
    
    for dig in str(binario_x):
    
        decimal_x+=int(dig)*(2**exponente)
        exponente-=1
    
    exponente=len(str(binario_y))-1
    
    for dig in str(binario_y):
    
        decimal_y+=int(dig)*(2**exponente)
        exponente-=1
    
    return (decimal_x, decimal_y)

""""
Entrada: Coordenada x (String), Coordenada y (String)
Retorno: tupla (int, int)
*
Se encarga de convertir cada coordenada en octal a su valor correspondiente en decimal y retorna 
una tupla de las coordenadas ya convertidas a numero decimal. 
""" 
def transformar_octal(octal_x, octal_y):
    
    exponente=len(str(octal_x))-1
    decimal_x=0
    decimal_y=0
    
    for dig in str(octal_x):
    
        decimal_x+=int(dig)*(8**exponente)
        exponente-=1
    
    exponente=len(str(octal_y))-1
    
    for dig in str(octal_y):
    
        decimal_y+=int(dig)*(8**exponente)
        exponente-=1
    
    return (decimal_x, decimal_y)

""""
Entrada: Coordenada x (String), Coordenada y (String)
Retorno: tupla(int, int)
*Se encarga de convertir cada coordenada en Hexadecimal a su valor correspondiente en decimal, para esto 
se requirio crear un diccionario con las letras y su respectivo valor en el sistema hexadecimal. 
Retorna una tupla de las coordenadas ya convertidas a numero decimal.
""" 
def transformar_hexadecimal(hexa_x, hexa_y):
    
    dicc_hexa={"A": 10, "B":11, "C":12,"D":13,"E":14,"F":15}
    decimal_x=0
    decimal_y=0
    exponente=len((hexa_x))-1
    
    for dig in hexa_x:
    
        if dig in dicc_hexa:
    
            decimal_x+=dicc_hexa[dig]*(16**exponente)
            exponente-=1
    
        else:
    
            decimal_x+=int(dig)*(16**exponente)
            exponente-=1
    
    exponente=len((hexa_y))-1
    
    for dig in hexa_y:
    
        if dig in dicc_hexa:
    
            decimal_y+=dicc_hexa[dig]*(16**exponente)
            exponente-=1
    
        else:
    
            decimal_y+=int(dig)*(16**exponente)
            exponente-=1
    
    return (decimal_x, decimal_y)

""""
Entrada: columna(String), fila(String), opcion(Int)
Retorno: tuplas de la forma -> (Int, Int)
*
Canaliza la transformacion a otras funciones que la ejecutan, segun la opcion que se ingrese sera la transformacion que se haga. 
Se utilizo principalmente para modularizar en codigo
""" 
def convertir(columna,fila,opcion):
    
    if(opcion == 1):
        return transformar_binario(columna,fila)
    
    else:
    
        if(opcion == 2): 
            return transformar_octal(columna,fila)
    
        else:
    
            return transformar_hexadecimal(columna.upper(),fila.upper())

""""
Entrada: tablero(Matriz), fila(Int), columna(Int), opcion(Int)
Retorno: Ninguno
*
Se utiliza para actualizar el tablero, inicialmente verifica si la letra coincide con la base numerica ingresada.
En caso de coincidir se actualiza la posicion con un ´0´ para marcar asi la posicion como lista. De no coincidir 
la base con su letra asociada no se realiza nada en el tablero

""" 
def verificar_match(tablero,fila,columna,opcion):
    
    letra = tablero[fila][columna]
    
    if (letra == 'X'):
        letra = 1
    
    else:
    
        if(letra == 'Y'): 
            letra = 2
    
        else:
    
            if (letra == 'Z'):
                letra = 3
    
    if (str(letra) == str(opcion)):
        tablero[fila][columna] = '0'
    
    return

""""
Entrada: opcion(String), coordenada x (String), coordenada y (String)
Retorno: Booleano
*
Evalúa que las coordenadas ingresadas a traves del input concuerden con los digitos válidos a la base numerica
especificada, en caso de que un digito no corresponda a lo aceptado por la base numerica devuelve un False, 
en caso contrario significa que los numeros de las coordenadas concuerdan con su base numerica y se retorna True.
""" 
def validar_numero(opcion, x, y):
    
    if opcion=="1":
    
        for digito in x:
    
            if (int(digito)!=1 and int(digito)!=0):
                return False
    
        for digito in y:
    
            if (int(digito)!=1 and int(digito)!=0):
                return False
    
        return True

    elif opcion=="2":
    
        for digito in x:
    
            if (int(digito)<0 or int(digito)>7):
                return False
    
        for digito in y:
    
            if (int(digito)<0 or int(digito)>7):
                return False            
    
        return True
    
    elif opcion=="3":
    
        digitos_validos="0123456789ABCDEF"
    
        for digito in x:
    
            if digito not in digitos_validos:
                return False
    
        for digito in y:
    
            if digito not in digitos_validos:
                return False
    
        return True

""""
Entrada: numero(Int)
Retorno: numero(String)
*
Se usa el metodo de los restos para ir obteniendo la cadena en binario. Se hace division entera por la base 
numerica(2) hasta llegar al 0. Una vez se termina, queda el numero al reves debido al orden en que se fueron agregando 
los restos de las divisiiones al string resultante, por esto el retorno esta en la forma: resultado[::-1]
"""  
def bonus_binario(numero):
    resultado = ""
    if(numero==0):
        return"0"      
    while(numero!=0): 
        resto = numero%2
        numero = numero//2
        resultado = resultado + str(resto)  
    return resultado[::-1] 

""""
Entrada: numero(Int)
Retorno: numero(String)
*
Se usa el metodo de los restos para ir obteniendo la cadena en octal. Se hace division entera por la base 
numerica(8) hasta llegar al 0. Una vez se termina, queda el numero al reves debido al orden en que se fueron agregando 
los restos de las divisiiones al string resultante, por esto el retorno esta en la forma: resultado[::-1]. 
""" 
def bonus_octal(numero):
    resultado = ""
    if(numero==0):
        return"0"      
    while(numero!=0): 
        resto = numero%8
        numero = numero//8
        resultado = resultado + str(resto)  
    return resultado[::-1] 

""""
Entrada: numero(Int)
Retorno: numero(String)
*
Se usa el metodo de los restos para ir obteniendo la cadena en hexadecimal. Se hace division entera por la base 
numerica(16) hasta llegar al 0. Una vez se termina, queda el numero al reves debido al orden en que se fueron agregando 
los restos de las divisiiones al string resultante, por esto el retorno esta en la forma: resultado[::-1]. En este caso
los restos podrian ser [10,11,12,13,14,15] (en decimal), por lo que estos se deben reemplazar segun corresponda antes de 
ser agregados a la cadena resultante. 
""" 
def bonus_hexa(numero):
    dicc_hexa = {10:"A",11:"B",12:"C",13:"D",14:"E",15:"F"}
    llaves = [10,11,12,13,14,15] 
    resultado=""
    if(numero==0):
        return"0" 
    while(numero!=0): 
        resto = numero%16
        if(resto in llaves):
            resto = dicc_hexa[resto]
        numero = numero//16
        resultado = resultado + str(resto)  
    return resultado[::-1]



largo = int(input("Indique el largo del tablero: "))
naves_enemigas = int(input("Indique cantidad de naves: "))
juego, enemigos = crear_mapa(largo, naves_enemigas)

while(verificar_tabero(juego,largo)):
    
    visualizar_mapa(juego)
    
    print("\n Binario->1 || Octal->2 || Hexadecimal->3 ")
    opcion = int(input("Seleccione la base numerica: "))
    columna_ingresada =input("Escriba el numero de columna: ") 
    fila_ingresada = input("Escriba el numero de fila: ")
    
    numero_valido=validar_numero(str(opcion), str(columna_ingresada).upper(), str(fila_ingresada).upper())
    
    if numero_valido:
        (columna_transformada , fila_transformada) = convertir(str(columna_ingresada), str(fila_ingresada),  opcion)
        verificar_match(juego, fila_transformada, columna_transformada, opcion)
    
    else:
        print("\nNumero invalido\n")

visualizar_mapa(juego)
print("JUEGO TERMINADO!!")    
input()