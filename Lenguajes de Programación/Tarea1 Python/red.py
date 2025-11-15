import re

#Expresiones regulares usadas para el comando "empresa"
nombre_producto_en_empresas=r"(?<=-)[a-z0-9][a-z0-9-\.]*(?=\,|\])" 
precio=r"(\$[1-9]([0-9]{1,2}|(\.[0-9]{3})*)(\.[0-9]{3})*(?![0-9]*\.?[0-9])|\$0(?![0-9]*\.?[0-9]))" 
lista_de_produccion=rf"\[(?<=\[)\#[A-Z1-9][A-Z0-9]*-{precio}-{nombre_producto_en_empresas}(\,(?<=\,)\#[A-Z1-9][A-Z0-9]*-{precio}-{nombre_producto_en_empresas})*\]"
rut=r"(?<=\.)([1-9]\d*-(\d|k))" 
nombre_emp=r"[A-Z][A-Za-z 0-9-]*(?=\.)" 
comando_empresa=rf"^{nombre_emp}\.{rut}\.{lista_de_produccion}$"

#Expresiones regulares usadas para el comando "venta"
nombre_emp_vendedora=r"(?<=\()[A-Z][A-Za-z 0-9-]*(?=\.)"
nombre_emp_compradora=r"(?<=>)[A-Z][A-Za-z 0-9-]*(?=\.)"
nombre_producto_en_ventas=r"(?<=\.)[a-z0-9][a-z0-9-\.]*(?=-)"
decimal = r"(?<=x)(([1-9][0-9]*(\.[0-9]*[1-9])?)|(0\.[0-9]*[1-9]))(?=\))"
id_=r"(?<=\,|\[|\.)\#[A-Z1-9][A-Z0-9]*"
rut_vendedora=r"(?<=\()([1-9]\d*-(\d|k))(?=\.)"
rut_compradora=r"(?<=>)([1-9]\d*-(\d|k))(?=\.)"
venta=rf"\(({nombre_emp_vendedora}|{rut_vendedora})\.({nombre_producto_en_ventas}|{id_})->({nombre_emp_compradora}|{rut_compradora})\.x{decimal}\)"

#Expresiones regulares para las consultas ver_empresa, ver_ventas y buscar_MP
nombre_emp_comandos=r"(?<=\s)[A-Z][A-Za-z 0-9-]*$" 
ver_empresa=r"^ver_empresa (?<=\s)([A-Z][A-Za-z 0-9-]*|([1-9]\d*-(\d|k)))$" 
ver_ventas=r"^ver_ventas (?<=\s)([A-Z][A-Za-z 0-9-]*|([1-9]\d*-(\d|k)))$" 
buscar_MP=r"^buscar_MP (?<=\s)([A-Z][A-Za-z 0-9-]*|([1-9]\d*-(\d|k)))$" 
rut_comandos=r"(ver_empresa|buscar_MP|ver_ventas) (?<=\s)([1-9]\d*-(\d|k))" 

def Ver_Empresa(linea, lista, output):
    '''
    ***
    linea: string
    lista: lista
    output: archivo
    ***
    Retorno: No hay
    ***
    Recibe la consulta ver_empresa, las empresas en la linea de produccion y el archivo output.
    Por expresiones regulares se identifica el nombre o rut dado en la consulta, si el nombre o rut no existe
    entonces se escribe en el output el mensaje correspondiente a ese caso, si el nombre o rut existe se encuentra
    la empresa consultada y se escribira en el output su nombre, rut y productos.
    ***
    '''   
    existe_nombre=False
    existe_rut=False 
    r_empresa=re.search(rut_comandos, linea)
    n_empresa=re.search(nombre_emp_comandos, linea)
        
    if n_empresa:
        for empresa in lista:
    
            if(n_empresa.group()==empresa.nombre):
                existe_nombre=True
                output.write("VER EMPRESA:\n")
                output.write(f"- {empresa.nombre}\n")
                output.write(f"- {empresa.rut}\n")
                output.write("- [\n")
        
                for producto in empresa.productos:
        
                    productos='-'.join(producto)
                    output.write(f"{productos}\n")
        
                output.write("]\n")
        
        if existe_nombre==False:
            output.write(f"No existe la empresa con el nombre {n_empresa.group()} dado\n")
        
    if r_empresa:
        rut_empresa=re.split(" ", r_empresa.group())
            
        for empresa in lista:
    
            if(rut_empresa[1]==empresa.rut):
                existe_rut=True
                output.write("VER EMPRESA:\n")
                output.write(f"- {empresa.nombre}\n")
                output.write(f"- {empresa.rut}\n")
                output.write("- [\n")
        
                for producto in empresa.productos:
        
                    productos='-'.join(producto)
                    output.write(f"{productos},\n")
        
                output.write("]\n")
            
        if existe_rut==False:
            output.write(f"No existe la empresa con el rut {rut_empresa[1]} dado\n")

def total(precio, unidad): 
    '''
    ***
    precio: string
    unidad: string
    ***
    Retorno: string
    ***
    Recibe el precio y la cantidad vendida como strings, se hace un casting a float
    y se multiplica para obtener el costo total(el costo total se redondea), luego ese resultado
    se vuelve a pasar a string con el formato de dinero $x.xxx.xxx y se retorna.
    ***
    '''
    dinero=precio[1:] 
    Precio=float(dinero.replace('.','')) 
    Unidad=float(unidad)
    Total=round(Precio*Unidad)
    
    total_formateado = "${:,.0f}".format(Total).replace(",", ".")
    return total_formateado

def recuperar_precio(empresa, producto):
    '''
    ***
    empresa: clase Empresa
    producto: string
    ***
    Retorno: string
    ***
    Recibe la empresa y el nombre del producto, recorre los productos de la empresa
    hasta encontrar el producto que tenga el mismo nombre proporcionado por parametro.
    Cuando encuentre el producto se retornara el precio de ese producto.
    ***
    '''
    for prod in empresa.productos:
        
        if producto==prod[2]:
            dinero=prod[1]
            return dinero
    return

def recuperar_producto(empresa, producto):
    '''
    ***
    empresa: clase Empresa
    producto: string
    ***
    Retorno: lista
    ***
    Recibe la empresa y el nombre del producto, recorre los productos de la empresa
    hasta encontrar el producto que tenga el mismo nombre proporcionado por parametro.
    Cuando encuentre el producto se retornara la lista que contiene el id, precio y el 
    nombre del producto.
    ***
    '''
    for prod in empresa.productos:

        if producto==prod[2]:
            return prod        
    
def Ver_Ventas(linea, lista, output): 
    '''
    ***
    linea: string
    lista: lista
    output: archivo
    ***
    Retorno: No hay
    ***
    Recoge la consulta ver_ventas("linea") y a partir de las expresiones regulares encuentra el nombre o rut pasado en la consulta,
    si el nombre o rut no esta en la linea de produccion entonces se hace la salida correspondiente por el output, si el nombre o 
    rut existe se procede a escribir en el output el nombre, rut y las ventas hechas por la empresa. Para encontrar el precio total y
    el producto junto con su id y precio se requirio la llamada de las funciones recuperar_precio, recuperar_producto y total. 
    ***
    '''
    existe_nombre=False
    existe_rut=False
    cant=0
    r_empresa=re.search(rut_comandos, linea)
    n_empresa=re.search(nombre_emp_comandos, linea)
        
    if n_empresa:
        for empresa in lista:
        
            if(n_empresa.group()==empresa.nombre):
                existe_nombre=True
                output.write("VER VENTAS:\n")
                output.write(f"- {empresa.nombre}\n")
                output.write(f"- {empresa.rut}\n")
                output.write("- [\n")

                
                for compradora in empresa.ventas:
                    cant=0
                    
                    for listita in empresa.ventas[compradora]:
                        
                        cant+=1
                        
                        if cant>1:
                            output.write("/ ")
                        
                        produc=listita[0]
                        precio=recuperar_precio(empresa, produc)
                        producto=recuperar_producto(empresa, produc)
                        costo_total=total(precio, listita[2])
                        output.write(f"{producto[0]}-{producto[1]}-{producto[2]} x{listita[2]} {costo_total} ")
                    
                    output.write(f"-> {compradora},\n")
                
                output.write("]\n")

        if existe_nombre==False:
            output.write(f"No existe la empresa con el nombre {n_empresa.group()} dado\n")
    
    cant=0
    
    if r_empresa:
        rut_empresa=re.split(" ", r_empresa.group())
        
        for empresa in lista:
        
            if(rut_empresa[1]==empresa.rut):
                existe_rut=True
                output.write("VER VENTAS:\n")
                output.write(f"- {empresa.nombre}\n")
                output.write(f"- {empresa.rut}\n")
                output.write("- [\n")

                
                for compradora in empresa.ventas:
                    
                    cant=0
                    
                    for listita in empresa.ventas[compradora]:
                        
                        cant+=1
                        
                        if cant>1:
                            output.write("/ ")
                        
                        produc=listita[0]
                        precio=recuperar_precio(empresa, produc)
                        producto=recuperar_producto(empresa, produc)
                        costo_total=total(precio, listita[2])
                        output.write(f"{producto[0]}-{producto[1]}-{producto[2]} x{listita[2]} {costo_total} ")
                       
                    output.write(f"-> {compradora},\n")
        
                output.write("]\n")
                
                
                
        if existe_rut==False:
            output.write(f"No existe la empresa con el rut {rut_empresa[1]} dado\n")
  

def genera_ciclo(emp_vendedora, emp_compradora, lista_empresas):
    '''
    ***
    emp_vendedora: string
    emp_compradora: string
    lista_empresas: lista
    ***
    Retorno: booleano
    ***
    Recoge el nombre de la empresa vendedora, compradora y las empresas en la linea de produccion.
    Se recorren las empresas en la linea de produccion hasta encontrar la empresa compradora, luego se verifica 
    que la empresa vendedora no sea parte de las ventas de la empresa compradora.
    Si la empresa vendedora si es parte eso significa que habria un ciclo y se retorna True, en caso contrario,
    se retorna False.
    ***
    '''
    hay_ciclo=False
    
    for empresa in lista_empresas: 
        
        if emp_compradora==empresa.nombre: 
            
            if emp_vendedora in empresa.ventas:
                hay_ciclo=True                
                
    return hay_ciclo 
def producto_repetido(empresa, compradora, producto):
    '''
    ***
    empresa: clase Empresa
    compradora: string
    producto: string
    ***
    Retorno: booleano
    ***
    Recibe la empresa vendedora, el nombre de la empresa compradora y el nombre del producto.
    Lo que se hace es recorrer los productos vendidos a la empresa compradora por parte del empresa vendedora
    buscando si hay alguna coincidencia entre el producto dado como argumento y alguno de los productos ya vendidos.
    Si encuentra coincidencia retorna True, en caso contrario, retorna False.
    ***
    '''
    for producto_vendido in empresa.ventas[compradora]:
        
        if (producto_vendido[0]==producto):
            return True
    
    return False

def inscribir_ventas(Output, lista, venta):
    '''
    ***
    Output: archivo
    lista: lista
    venta: string
    ***
    Retorno: No hay
    ***
    Se entrega la linea correspondiente al comando "venta" y a partir de las expresiones regulares se identifica
    el nombre/rut de la empresa vendedora y compradora, el id/nombre del producto vendido y la cantidad vendida.
    La funcion se encarga de inscribir la venta de la empresa vendedora hacia la empresa compradora del producto 
    asociado al id/nombre correspondiente. Para llevar a cabo esa accion antes se verifica que: 
    El nombre/rut de la empresa vendedora o compradora exista, id/nombre del producto este dentro de los productos 
    de la empresa vendedora, no se genere un ciclo, la empresa no intente venderse a si misma y por ultimo que el 
    producto que se intente vender no se haya vendido anteriormente a la misma empresa.
    Si se cumple lo anterior, se registra exitosamente la venta, en caso contrario, se escribira en el output el mensaje
    correspondiente.
    '''
    
    rutV=re.search(rut_vendedora, venta)#Empresa vendedora representada por su rut
    nombreV=re.search(nombre_emp_vendedora, venta)#Empresa vendedora representada por su nombre
    rutC=re.search(rut_compradora, venta)#Empresa compradora representada por su rut
    nombreC=re.search(nombre_emp_compradora, venta)#Empresa compradora representada por su nombre
    id_prod=re.search(id_ , venta) #Producto representado por su id
    producto_vendido=re.search(nombre_producto_en_ventas, venta) #Producto representado por su nombre
    cant=re.search(decimal, venta) #Cantidad vendida
    nombreVend=""
    nombreComp=""
    Nombre_producto=""
    Id_producto=""
    rut_comp=False
    rut_vend=False
    nombre_Comp=False
    nombre_Vend=False
    id_existe=False
    nombrepro_existe=False
    
    if rutV:
        for empresa in lista:
            
            if(rutV.group()==empresa.rut):
                rut_vend=True
                nombreVend=empresa.nombre 
        
        if rut_vend==False:
            Output.write(f"No se pudo crear conexion, no existe tal {rutV.group()}\n")
          
        if id_prod:
            for empresa in lista:
            
                for producto in empresa.productos:
                
                    if(producto[0]==id_prod.group() and nombreVend==empresa.nombre):
                        id_existe=True
                        Nombre_producto=producto[2]
              
        if producto_vendido:
            for empresa in lista:
                
                for producto in empresa.productos:
                    
                    if(producto[2]==producto_vendido.group() and nombreVend==empresa.nombre):
                        nombrepro_existe=True
                        Id_producto=producto[0]
        
        if rutC:
            for empresa in lista:
                
                if (rutC.group()==empresa.rut):
                    rut_comp=True
                    nombreComp=empresa.nombre
                           
            if nombreVend==nombreComp and nombreVend!="":
                Output.write(f"La empresa {nombreComp} no puede venderse a si misma\n")
            
            else:
                ciclo=genera_ciclo(nombreVend, nombreComp, lista)
        
                if ciclo==False:
                    for empresa in lista:
                        
                        if ((nombreVend == empresa.nombre) and (id_prod) and (Nombre_producto!="") and nombreComp!=""):
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                    
                            repetido=producto_repetido(empresa, nombreComp,Nombre_producto)
                        
                            if repetido==False:
                                lista_venta=[Nombre_producto, id_prod.group(), cant.group()]
                                empresa.ventas[nombreComp].append(lista_venta)
                                
                            else:
                                Output.write(f"La empresa {nombreVend} ya le vende {Nombre_producto} a {nombreComp}\n")
                            
                        elif ((nombreVend == empresa.nombre) and (producto_vendido) and (Id_producto!="") and nombreComp!=""):   
                        
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                            
                            repetido=producto_repetido(empresa, nombreComp,producto_vendido.group())
                            
                            if repetido == False:
                                lista_venta=[producto_vendido.group(), Id_producto, cant.group()]
                                empresa.ventas[nombreComp].append(lista_venta)
                        
                            else:
                               Output.write(f"La empresa {nombreVend} ya le vende {producto_vendido.group()} a {nombreComp}\n")
                
                    if rut_comp==False and rut_vend==True:
                        Output.write(f"No se pudo crear conexion, no existe tal {rutC.group()}\n")
                    
                    if id_prod:
                        if (id_existe==False and (rut_vend==True and rut_comp==True)): 
                            Output.write(f"No se pudo crear conexion, no existe tal {id_prod.group()}\n") 
                
                    elif producto_vendido:
                        if (nombrepro_existe==False and (rut_vend==True and rut_comp==True)):
                            Output.write(f"No se pudo crear conexion, no existe tal {producto_vendido.group()}\n") 
            
                else:
                    Output.write(f"La venta {venta} genera un ciclo\n")
                    
        elif nombreC:
            
            for empresa in lista:
        
                if (nombreC.group()==empresa.nombre):
                    nombre_Comp=True
                    nombreComp=empresa.nombre
                
            if nombreVend==nombreComp and nombreVend!="":     
                Output.write(f"La empresa {nombreComp} no puede venderse a si misma\n")
            
            else:
                ciclo=genera_ciclo(nombreVend, nombreComp, lista)
            
                if ciclo==False:
                    for empresa in lista:
                    
                        if ((nombreVend == empresa.nombre) and (id_prod) and (Nombre_producto!="") and nombreComp!=""):
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                            
                            repetido=producto_repetido(empresa, nombreComp,Nombre_producto)
                        
                            if repetido==False:                                
                                lista_venta=[Nombre_producto, id_prod.group(), cant.group()] 
                                empresa.ventas[nombreComp].append(lista_venta)
                                
                            else:
                                Output.write(f"La empresa {nombreVend} ya le vende {Nombre_producto} a {nombreComp}\n")
                            
                        elif ((nombreVend == empresa.nombre) and (producto_vendido) and (Id_producto!="") and nombreComp!=""):                           
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                            
                            repetido=producto_repetido(empresa, nombreComp,producto_vendido.group())
                            
                            if repetido == False: 
                                lista_venta=[producto_vendido.group(), Id_producto, cant.group()]
                                empresa.ventas[nombreComp].append(lista_venta)
                                
                            else:
                               Output.write(f"La empresa {nombreVend} ya le vende {producto_vendido.group()} a {nombreComp}\n")
                    
            
                    if nombre_Comp==False and rut_vend==True:
                        Output.write(f"No se pudo crear conexion, no existe tal {nombreC.group()}\n")
                    
                    if id_prod:
                        if (id_existe==False and (rut_vend==True and nombre_Comp==True)): 
                            Output.write(f"No se pudo crear conexion, no existe tal {id_prod.group()}\n") 
                
                    elif producto_vendido:
                        if (nombrepro_existe==False and (rut_vend==True and nombre_Comp==True)):
                            Output.write(f"No se pudo crear conexion, no existe tal {producto_vendido.group()}\n")

                else:
                    Output.write(f"La venta {venta} genera un ciclo\n")
    
    elif nombreV:
        for empresa in lista:
            
            if(nombreV.group()==empresa.nombre):
                nombre_Vend=True
                nombreVend=empresa.nombre 
        
        if nombre_Vend==False:
            Output.write(f"No se pudo crear conexion, no existe tal {nombreV.group()}\n")
        
        if id_prod:
            for empresa in lista:
            
                for producto in empresa.productos:
                
                    if(producto[0]==id_prod.group() and nombreVend==empresa.nombre):
                        id_existe=True
                        Nombre_producto=producto[2]
            
        if producto_vendido:
            for empresa in lista:
                
                for producto in empresa.productos:
                    
                    if(producto[2]==producto_vendido.group() and nombreVend==empresa.nombre):
                        nombrepro_existe=True
                        Id_producto=producto[0]
            
        if rutC:
            for empresa in lista:
                
                if (rutC.group()==empresa.rut):    
                    rut_comp=True
                    nombreComp=empresa.nombre    

            if nombreVend==nombreComp and nombreVend!="":     
                Output.write(f"La empresa {nombreComp} no puede venderse a si misma\n")
            
            else:                           
                ciclo=genera_ciclo(nombreVend, nombreComp, lista)        
            
                if ciclo==False:
                    for empresa in lista:
                    
                        if ((nombreV.group() == empresa.nombre) and (id_prod) and (Nombre_producto!="") and nombreComp!=""):
                            if (nombreComp not in empresa.ventas): 
                                empresa.ventas[nombreComp]=[]
                
                            repetido=producto_repetido(empresa, nombreComp,Nombre_producto)
                        
                            if repetido==False:
                                lista_venta=[Nombre_producto, id_prod.group(), cant.group()]
                                empresa.ventas[nombreComp].append(lista_venta)
                            
                            else:
                                Output.write(f"La empresa {nombreVend} ya le vende {Nombre_producto} a {nombreComp}\n")
                            
                        elif ((nombreV.group() == empresa.nombre) and (producto_vendido) and (Id_producto!="") and nombreComp!=""):   
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                            
                            repetido=producto_repetido(empresa, nombreComp,producto_vendido.group())
                            
                            if repetido == False:
                                lista_venta=[producto_vendido.group(), Id_producto, cant.group()]                               
                                empresa.ventas[nombreComp].append(lista_venta)
                                
                            else:
                               Output.write(f"La empresa {nombreVend} ya le vende {producto_vendido.group()} a {nombreComp}\n")
                           
                    if rut_comp==False and nombre_Vend==True: 
                        Output.write(f"No se pudo crear conexion, no existe tal {rutC.group()}\n")
                    
                    if id_prod:
                        if (id_existe==False and (nombre_Vend==True and rut_comp==True)): 
                            Output.write(f"No se pudo crear conexion, no existe tal {id_prod.group()}\n") 
                
                    elif producto_vendido:
                        if (nombrepro_existe==False and (nombre_Vend==True and rut_comp==True)):
                            Output.write(f"No se pudo crear conexion, no existe tal {producto_vendido.group()}\n")      
                else:
                    Output.write(f"La venta {venta} genera un ciclo\n")
                
        
        
        elif nombreC:
            for empresa in lista:
                
                if (nombreC.group()==empresa.nombre):
                    nombre_Comp=True
                    nombreComp=empresa.nombre
            
            if nombreVend==nombreComp and nombreVend!="":     
                Output.write(f"La empresa {nombreComp} no puede venderse a si misma\n")
            
            else:             
                ciclo=genera_ciclo(nombreVend, nombreComp, lista)
            
                if ciclo==False:
                    for empresa in lista:
                        
                        if ((nombreV.group() == empresa.nombre) and (id_prod) and (Nombre_producto!="") and nombreComp!=""):
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                        
                            repetido=producto_repetido(empresa, nombreComp,Nombre_producto)
                        
                            if repetido==False:
                                lista_venta=[Nombre_producto, id_prod.group(), cant.group()]
                                empresa.ventas[nombreComp].append(lista_venta)
                            
                            else:
                                Output.write(f"La empresa {nombreVend} ya le vende {Nombre_producto} a {nombreComp}\n")
                            
                        elif ((nombreV.group() == empresa.nombre) and (producto_vendido) and (Id_producto!="") and nombreComp!=""):   
                        
                            if (nombreComp not in empresa.ventas):
                                empresa.ventas[nombreComp]=[]
                            
                            repetido=producto_repetido(empresa, nombreComp,producto_vendido.group())
                            
                            if repetido == False:
                                lista_venta=[producto_vendido.group(), Id_producto, cant.group()]                               
                                empresa.ventas[nombreComp].append(lista_venta)
                        
                            else:
                               Output.write(f"La empresa {nombreVend} ya le vende {producto_vendido.group()} a {nombreComp}\n")

                    if nombre_Comp==False and nombre_Vend==True: 
                        Output.write(f"No se pudo crear conexion, no existe tal {nombreC.group()}\n")
                    
                    if id_prod:
                        if (id_existe==False and (nombre_Vend==True and nombre_Comp==True)): 
                            Output.write(f"No se pudo crear conexion, no existe tal {id_prod.group()}\n") 
                
                    elif producto_vendido:
                        if (nombrepro_existe==False and (nombre_Vend==True and nombre_Comp==True)):
                            Output.write(f"No se pudo crear conexion, no existe tal {producto_vendido.group()}\n") 
                else: 
                    Output.write(f"La venta {venta} genera un ciclo\n")

                      
def validar_digito(rut):
    '''
    ***
    rut : string
    ***
    Retorno: booleano
    ***
    Se entrega un rut como string y se aplica el algoritmo para encontrar cual es el digito verificador
    correcto para ese rut, luego se compara el digito verificador del rut pasado como argumento con el 
    digito verificador correcto, si ambos digitos son iguales entonces se devuelve un True, en caso contrario,
    se retorna un False.
    '''
    rut_sin_ver=rut[:-2]
    digito=rut[-1]
    reversa=""
    
    for numero in rut_sin_ver:
        reversa=numero + reversa
    
    i=2
    result=0
   
    for numero in reversa:
       
       if(numero!="-"):
            if(i!=7):
                mult=int(numero)*i
                result+=mult
                i+=1
            
            else:
                mult=int(numero)*i
                result+=mult
                i=2 
       else:
           break    
    
    resto=result%11
    digito_correcto=11-resto
    dig_corr=str(digito_correcto)
    
    if(digito_correcto==11):
        dig_corr="0"
    
    elif(digito_correcto==10):
        dig_corr="k"
    
    else:
        dig_corr=str(digito_correcto)
    
       
    if(dig_corr!=digito):
        return False
    
    else:
        return True            


def repeticion_id(lista, lista_id): #Id será una lista con todos los id de productos que tenga una empresa
    '''
    ***
    lista: lista
    lista_id : lista
    ***
    Retorno: lista
    ***
    Recibe una lista con los id's de los productos de una empresa.
    Recorre la lista de los id's, las empresas en la linea de produccion y los productos que
    tiene cada empresa. Dentro de estos for la funcion busca una coincidencia entre los id's
    pasados por argumento y los id's de los productos de las empresas.
    Si encuentra una coincidencia entonces se retorna una lista con el id repetido y el booleano True,
    Si no encuentra coincidencia entonces se retorna una lista con texto vacio y el booleano False. 
    '''
    id_bool=[]
    
    for Id in lista_id:
        
        for empresa in lista:
    
            for listita in empresa.productos:
    
                if (Id==listita[0]):
                    id_bool=[Id, True]
                    return id_bool
    
    id_bool=["",False]
    return id_bool  


def repeticion_nombre(lista, nombre): 
    '''
    ***
    lista: lista
    nombre : string
    ***
    Retorno: booleano
    ***
    Recibe el nombre de una empresa.
    Recorre las empresas en la linea de produccion e identifica si el nombre de una de estas empresas
    coincide con el nombre pasado como argumento.
    Retorna True si encuentraa una coincidencia y False si no encuentra.
    '''
    for empresa in lista:
        
        if (empresa.nombre==nombre):
            return True
        
    return False   

 
def repeticion_rut(lista, rut):
    '''
    ***
    lista: lista
    rut : string
    ***
    Retorno: booleano
    ***
    Recibe el rut de una empresa y verifica que este no sea el rut de una empresa 
    ya registrada en la linea de produccion, si el rut ya es parte de una empresa registrada
    se retorna un True, en caso contrario, se retorna un False.
    '''
    for empresa in lista:
        
        if (empresa.rut==rut):
            return True
        
    return False



def crear_empresa(Output, lista, info_empresa, error): 
    '''
    ***
    Output : archivo
    lista: lista
    info_empresa: string
    error: archivo
    ***
    Retorno: No hay
    ***
    Recibe la linea correspondiente a el comando "empresa". A partir de expresiones regulares se identificara 
    el nombre, rut y la lista de productos de la empresa, con la ayuda de la funcion validar_digito verifica 
    que el digito verificador del rut sea valido, si el digito verificador es valido se procede a verificar que el rut, 
    nombre o id de un producto no sea ya uno utilizado por una empresa dentro de la linea de produccion, si ninguno 
    de esos campos se repite entonces se inscribe correctamente la empresa, en caso contrario, se escribira lo 
    correspondiente en el output. Si el digito verificador no es valido se procedera a escribir la salida en errores.txt.
    '''
    empresa_nombre=re.search(nombre_emp, info_empresa)
    
    if empresa_nombre:
        n=empresa_nombre.group()
         
    listaa=re.search(lista_de_produccion, info_empresa)    
    
    if listaa:    
       lista_argumento=listaa.group()
    
    hay_rut=(re.search(rut, info_empresa))
    
    verificar_dig=validar_digito(hay_rut.group())
    
    if verificar_dig==True: 
        if hay_rut:
            rut_empresa=hay_rut.group()
            
        id_lista=re.findall(id_, lista_argumento)
        
        Flag1=repeticion_rut(lista, rut_empresa)
        Flag2=repeticion_id(lista, id_lista)
        Flag3=repeticion_nombre(lista,n )
        
        if (Flag1 == False and Flag2[1]==False and Flag3==False ):  
            empresa_completa=Empresa(n, rut_empresa, lista_argumento)
            lista.append(empresa_completa)
        
        else:
            if Flag1==True:
                Output.write(f"{rut_empresa} ya se encuentra en la linea de produccion\n")
            
            elif Flag2[1]==True:
                Output.write(f"{Flag2[0]} ya se encuentra en la linea de produccion\n")
            elif Flag3==True:
                Output.write(f"{n} ya se encuentra en la linea de produccion")
    else:
        error.write(f"{info_empresa}\n")
    

class Empresa:
    '''
    ***
    Clase empresa, representara a una empresa que contenga nombre, rut, los productos de la empresa y sus ventas.
    ***
    ''' 
    def __init__(self, nombre, rut, lista, ventas=None): 
        '''
        ***
        self: Empresa
        nombre : string
        rut: string
        lista: string
        ventas: dict
        ***
        Recibe el nombre, rut y productos de la empresa.
        Se encarga de inicializar Empresa con su respectivo nombre, rut y con la llamada al metodo agregar_productos
        se le otorgan los productos de la empresa, "productos" sera una lista anidada donde cada lista interior 
        tendra la informacion de un producto, tambien inicializa ventas, que sera un diccionario, como None ya que en 
        un principio la empresa no tendra ninguna venta, la llave del diccionario sera el nombre de la empresa a la 
        que se le vendio.
        ''' 
        self.nombre = nombre
        self.rut = rut
        self.productos = []
        self.agregar_producto(lista)
        self.ventas = ventas if ventas is not None else {}
        
        #Cada producto será separado por una lista de tamaño 3
    def agregar_producto(self, lista):#Lista es el string de la lista de productos
        '''
        ***
        self: Empresa
        lista: string
        ***
        Recibe el string de la lista de productos de la empresa.
        Con la ayuda de las expresiones regulares identifica el id, precio y nombre de cada producto, esto lo almacena
        en una lista y luego la añade a la lista principal "productos".
        ''' 
        nombre_productos=re.findall(nombre_producto_en_empresas, lista)
        id_producto=re.findall(id_, lista)
        
        precios=re.findall(precio, lista) 
        lis=[] 
    
        for dinero in precios:
            lis.append(dinero[0])

        id_precio_nombre=[] 
        
        for i in range(len(nombre_productos)): 
          
            id_precio_nombre=[]
            id_precio_nombre.append(id_producto[i])
            id_precio_nombre.append(lis[i])
            id_precio_nombre.append(nombre_productos[i])
            
            self.productos.append(id_precio_nombre) 
        

#Uso para ya_es_MP
def cantidad_MP(lista, nombre_empresa):
    '''
    ***
    lista : lista
    nombre_empresa: string
    ***
    Retorno: int
    ***
    Recibe las empresas en la linea de produccion("lista") y el nombre de una empresa.
    La funcion recorre las empresas en la linea de produccion y para cada coincidencia donde el nombre 
    este en las ventas de una empresa, se sumara 1 a la variable cantidad.
    La funcion retornara la cantidad de empresas que le venden a la empresa "nombre_empresa"
    ''' 
    cantidad=0
    for empresa in lista:
    
        if nombre_empresa in empresa.ventas:
            cantidad+=1
    
    return cantidad

#Uso para Buscar_MP
def cantidad_MP2(lista, nombre_empresa):
    '''
    ***
    lista : lista
    nombre_empresa: lista
    ***
    Retorno: int
    ***
    Recibe las empresas en la linea de produccion("lista") y una lista con el nombre de la empresa junto 
    con su producto("nombre_empresa").
    La funcion recorre las empresas en la linea de produccion y para cada coincidencia donde el nombre dado en "nombre_empresa"
    este en las ventas de una empresa, se sumara 1 a la variable cantidad.
    La funcion retornara la cantidad de empresas que le venden a la empresa dada en "nombre_empresa"
    ''' 
    cantidad=0
    
    for empresa in lista:
    
        if nombre_empresa[0] in empresa.ventas:
            cantidad+=1
    
    return cantidad

def Ya_es_Mp(lista, nombre_empresa): 
    '''
    ***
    lista : lista
    nombre_empresa: string
    ***
    Retorno: booleano
    ***
    Recibe las empresas en la linea de produccion y el nombre de la empresa consultada en el comando buscar_MP.
    Con la ayuda de la funcion cantidad_MP se identifican la cantidad de empresas que le venden a la empresa consultada, 
    si cantidad=0 significa que la empresa ya es MP y se retorna True, en caso contrario, se retorna False.
    ''' 
    cantidad=cantidad_MP(lista, nombre_empresa)
    
    if cantidad==0:
        return True 
    
    return False 

def ExisteMP(linea, lista, Output):
    '''
    ***
    linea : string
    lista : lista
    Output: archivo
    ***
    Retorno: booleano
    ***
    Recibe la linea del comando buscar_MP y verifica que el nombre o rut dado en el exista dentro de la linea de produccion,
    en caso de que el nombre o rut no coincida con ninguna empresa, se escribe en el output que esa empresa no existe
    y se retorna False, en caso contrario, se retorna True. 
    ''' 
    existe_nombre=False
    existe_rut=False    
    r_empresa=re.search(rut_comandos, linea)
    n_empresa=re.search(nombre_emp_comandos, linea)
    
    if r_empresa:
        rut_empresa=re.split(" ", r_empresa.group())
        
        for empresa in lista:
        
            if(rut_empresa[1]==empresa.rut):
                existe_rut=True
                return True
        
        if existe_rut==False:
            Output.write(f"No existe la empresa con el rut {rut_empresa[1]} dado\n")
            return False
            
    elif n_empresa:
        for empresa in lista:
        
            if(n_empresa.group()==empresa.nombre):
                existe_nombre=True
                return True
        
        if existe_nombre==False:
            Output.write(f"No existe la empresa con el nombre {n_empresa.group()} dado\n")
            return False
        
def Output_MP(nombre_Consulta, lista, Mps, Output):
    '''
    ***
    nombre_consulta : string
    lista : lista
    Mps: lista
    Output: archivo
    ***
    Retorno: None
    ***
    La funcion se encarga de escribir en el archivo Output.txt la salida para el comando buscar_MP,  
    "Mps" es el retorno de la funcion buscar_MP. El nombre de cada MP esta en "Mps" y se recorre "lista" para 
    encontrar el rut de la MP, luego se recorre nuevamente "Mps" junto con "lista"(listas dentro de la linea de produccion) 
    para encontrar el id y el precio de cada empresa dentro de "Mps", una vez encontrados, se escribe en el Output.
    '''
    Output.write("BUSCAR MP:\n")
    Output.write(f"-{nombre_Consulta}, ")
    
    for empresa in lista:
    
        if empresa.nombre==nombre_Consulta:
            Output.write(f"{empresa.rut}\n")
            break
    
    Output.write("-[\n")
    
    for Mp in Mps:
        
        for empresa in lista:
    
               if empresa.nombre==Mp[0]:
                   for producto in empresa.productos:
    
                       if producto[2]==Mp[1]:
                           Output.write(f"{producto[0]}-{producto[1]}-{producto[2]} {empresa.nombre}")
    
        if Mp!=Mps[-1]:
            Output.write(",\n")
    
        else:
            Output.write("\n")
        
    Output.write("]\n")
        

def Buscar_MP(lista, nombre_empresa): 
    '''
    ***
    lista : lista
    nombre_empresa : lista
    ***
    Retorno: lista
    ***
    nombre_empresa es una lista anidada donde cada lista interior tendra largo 2, la posicion 0 indica el nombre de la empresa 
    y posicion 1 el nombre del producto. Se recorre nombre_empresa y con la ayuda de cantidad_MP2 se identifica cuantas empresas
    le venden a nombre_empresa[0], si cantidad es 0 significa que la empresa ya es MP, en caso contrario se recorrerá la lista
    "lista", que contiene las empresas dentro de la linea de produccion, hasta encontrar la/s empresa/s que le vende/n 
    a nombre_empresa[0], cada vez que encuentre una empresa, se agregara el nombre de esta y el producto vendido a nombres_MP.
    Esto se repetira(gracias a la recursividad) hasta encontrar todas las MP de la empresa consultada en el comando buscar_MP. 
    Una vez encontradas las empresas MP se retorna una lista anidada(nombre_MP) con los nombres de las MP y sus respectivos productos.
    '''
    nombres_MP=[]
    Mp_Prod=[]
    esta=False
    
    for i in nombre_empresa:
        
        esta=False
        cantidad=cantidad_MP2(lista, i)
        
        if cantidad==0:
            for n in nombres_MP:
    
                if i[0] in n :
                    esta=True
    
            if esta == False:
                nombres_MP.append(i)
        
        else:
            for empresa in lista:
                esta=False
                
                for n in nombres_MP:
    
                    if i[0] in n :
                        esta=True
                   
                if (i[0] in empresa.ventas) and (esta==False):
                    Mp_Prod=[empresa.nombre ,empresa.ventas[i[0]][0][0]]
                    nombres_MP.append(Mp_Prod)
                    cantidad-=1
    
                if cantidad==0:
                    break
    
    if nombre_empresa!=nombres_MP:
        return Buscar_MP(lista, nombres_MP)    
    
    else: 
        return nombres_MP
    
def main(input, output, error, lista_de_empresas):
    '''
    ***
    input : archivo
    output : archivo
    error : archivo
    lista_de_empresas: lista
    ***
    Retorno: No tiene
    ***
    La funcion se encarga de abrir los archivos y leer las lineas del archivo input.txt, gracias a las expresiones regulares se 
    identifica el comando puesto y llama a las funciones dependiendo que consulta sea, la funcion acaba cuando termina 
    de leer el archivo input, si hay un error en la sintaxis entonces escribe en el archivo errores.txt.
    '''
    Input =open(input, "r")
    Output =open(output, "w")
    Error=open(error, "w")
    
    for linea in Input:
        
        empresa=re.search(comando_empresa, str(linea))
        venta_=re.search(venta, str(linea))
        ver_emp=re.search(ver_empresa, str(linea))
        ver_ven=re.search(ver_ventas, linea)
        Bus_MP=re.search(buscar_MP, linea)
    
        if empresa:
            crear_empresa(Output, lista_de_empresas, empresa.group(), Error)
       
        elif venta_:
            inscribir_ventas(Output,lista_de_empresas, venta_.group())
        
        elif ver_emp:  
            Ver_Empresa(ver_emp.group(), lista_de_empresas, Output)
    
        elif ver_ven:
            Ver_Ventas(ver_ven.group(), lista_de_empresas, Output)
    
        elif Bus_MP:    
            r_empresa=re.search(rut_comandos, Bus_MP.group())
            n_empresa=re.search(nombre_emp_comandos, Bus_MP.group())
            
            if n_empresa:
                Existe=ExisteMP(Bus_MP.group(), lista_de_empresas, Output)
            
                if Existe==True:
                    Nombres_MP=[[n_empresa.group(), ""]]
                    Es_Mp=Ya_es_Mp(lista_de_empresas, Nombres_MP[0][0])
            
                    if Es_Mp:            
                        Output.write(f"La empresa {Nombres_MP[0][0]} ya es productor de MP\n")
            
                    else:    
                        nombres=Buscar_MP(lista_de_empresas, Nombres_MP)
                        Output_MP(Nombres_MP[0][0], lista_de_empresas, nombres, Output)
                    
            elif r_empresa:        
                rut_empresa=re.split(" ", r_empresa.group())
                  
                for empresa in lista_de_empresas:
        
                    if(rut_empresa[1]==empresa.rut):
                        nombre=empresa.nombre
                        Rut=empresa.rut
                        break
                    
                Existe=ExisteMP(Bus_MP.group(), lista_de_empresas, Output)
            
                if Existe==True:            
                    Nombres_MP=[[nombre, ""]]
                    Es_Mp=Ya_es_Mp(lista_de_empresas, Nombres_MP[0][0])
                
                    if Es_Mp:
                        Output.write(f"La empresa {Rut} ya es productor de MP\n")
            
                    else:    
                        nombres=Buscar_MP(lista_de_empresas, Nombres_MP)
                        Output_MP(Nombres_MP[0][0], lista_de_empresas, nombres, Output)              
        else:
            Error.write(f"{linea}")
    Output.close()
    Input.close()
    Error.close()

lista_de_empresas=[]
main("input.txt", "output.txt", "errores.txt", lista_de_empresas)   