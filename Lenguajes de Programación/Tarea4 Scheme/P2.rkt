#lang scheme

; ;Recibe un numero n, si n es 0 o menor, devuelve 1, en caso contrario se realiza
; ;la formula de Catalan, multiplicando (2(2n-1))/n+1 por la recursion de la funcion 
; ;pasando como parametro n-1.
; ;
; ;n: Representa al n-esimo numero de Catalan
(define (catalan_simple n)
  (if (<= n 0)
      1
      (* (/ (* 2 (- (* 2 n) 1)) (+ n 1)) (catalan_simple (- n 1)))
    )
  )


; ;Recibe un numero n, si n es 0 o menor, devuelve 1, en caso contrario se hace uso de un let
; ;que crea una funcion auxiliar con 2 parametros, uno sera el valor de n y el otro sera el resultado
; ;de la formula de Catalan, en esta funcion auxiliar se llamara recursivamente a la funcion aux
; ;hasta que el n("cant" en la funcion aux) sea 0, almacenando el resultado de la formula de Catalan
; ;en el parametro "valor" y mostrandolo una vez se llegue a 0.
; ;
; ;n: Parametro de la funcion catalan_cola, representa al n-esimo numero de Catalan
; ;valor: Parametro de la funcion aux, almacenara el valor del resultado de la formula de Catalan
; ;cant; Parametro de la funcion aux, representa al n-esimo numero de Catalan
(define (catalan_cola n)
  (if (<= n 0)
      1
      (let aux((valor 1) (cant n))
        (if (<= cant 0)
            valor
            (aux (* (/ (* 2 (- (* 2 cant) 1)) (+ cant 1)) valor) (- cant 1))
          )
       )
   )
)


