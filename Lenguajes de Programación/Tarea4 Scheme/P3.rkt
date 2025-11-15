#lang scheme
; ;Se encarga de calcular el digito "di" para cada mensaje y su funcion lambda correspondiente, para ello
; ;llama a la funcion "calculo_simple" que se encarga de entregar el digito "di" de un mensaje, luego hace
; ;recursion simple para calcular los digitos "di" de los demas mensajes, si los parametros pasados son listas
; ;vacias, devuelve una lista vacia, en caso contrario, retorna una lista con los digitos calculados para cada
; ;mensaje.
; ;
; ;mensajes: lista de mensajes.
; ;lista: lista de funciones lambda
(define descifrar_simple
  (lambda (mensajes lista)
    (if (or (null? mensajes) (null? lista))
        '()
        (let ((numero (calculo_simple (car mensajes) lista)))
          (cons numero (descifrar_simple (cdr mensajes) (cdr lista))))
     )
  )
)

; ;Esta funcion se encarga de llamar tanto a la funcion "numero" y a la funcion "sum" para
; ;calcular correctamente el "di", retornando como valor el "di".
; ;
; ;mensaje: Lista con los valores de un solo mensaje
; ;lista: Lista de funciones lambda
(define (calculo_simple mensaje lista)
  (let aux_calculo ((men mensaje) (li lista) (largo (length mensaje)))
    (if (null? men) 
        0
        (numero_simple (suma_simple mensaje lista) largo)
     )
   )
 )

; ;Se encarga de sumar todos los resultados de la aplicacion de la funcion lambda a cada
; ;numero del mensaje, para ello se usa recursion simple.
; ;
; ;mensaje: Solo un mensaje, es decir, una sola lista con los valores del mensaje.
; ;lista: lista de funciones lambda
(define (suma_simple mensaje lista)
  (if (null? mensaje) 
        0
        (+ ((car lista) (car mensaje)) (suma_simple (cdr mensaje) lista))))

; ;Calcula el digito di a partir de la suma total y el largo del mensaje
; ;
; ;sum: Suma total del mensaje al que se le aplico su funcion lambda
; ;lar: Largo del mensaje
(define (numero_simple sum lar)
  (remainder (floor (/ sum lar)) 10))


; ;Recibe los mensajes y la lista de funciones, en caso de que sean listas vacias devuelve
; ;una lista vacia, en otro caso, se crea una funcion aux que a su vez llama a la
; ;funcion "calculo_cola" para obtener el digito di de un mensaje y luego hace recursion de cola a la funcion aux
; ;para ir calculando el digito di de cada mensaje e ir añadiendo el numero
; ;a la lista que se va a retornar.
; ;
; ;mensajes: lista de listas que representan a los mensajes
; ;lista: lista de funciones lambda
(define descifrar_cola
  (lambda (mensajes lista)
    (if (or (null? mensajes) (null? lista))
        '()
        (let aux ((men mensajes) (lis lista) (ret '()))
          (if (null? men)
              ret
              (let ((numero (calculo_cola (car men) lis)))
                (aux (cdr men) (cdr lis) (append ret (list numero))))
          )
        )
     )
  )
)

; ;Calcula el digito di para un mensaje y su funcion lambda correspondiente, para ello
; ;se hace recursion de cola hasta que el mensaje sea una lista vacia, cuando sea vacia
; ;se retorna el digito di correspondiente a un solo mensaje.
; ;
; ;mensaje:Lista que corresponde a un solo mensaje.
; ;lista: Lista de funciones lambda, dentro de la funcion calculo_cola solo se utiliza la primera
; ;funcion lambda de la lista(la cual es la funcion lambda que le corresponde al mensaje)
; ;suma: Suma de los resultados de la funcion lambda para cada valor que hay dentro de
; ;la lista de mensaje. Utilizada para calcular el promedio.
; ;cant: Servira para saber el largo total del mensaje, utilizado para sacar el promedio.
(define (calculo_cola mensaje lista)
  (let aux_calculo ((men mensaje) (li lista) (suma 0) (cant 0))
    (if (null? men) 
        (remainder (floor (/ suma cant)) 10)  
        (aux_calculo (cdr men) li (+ ((car li) (car men)) suma) (+ cant 1))
    )
  )
)




