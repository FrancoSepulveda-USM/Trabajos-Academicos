#lang scheme
; ;Variable creada para representar al porcentaje menor
(define menor 120)

; ;Funcion principal, se encarga de reiniciar el valor de "menor" en 120 para poder encontrar correctamente el 
; ;porcentaje menor en la funcion liberaraux, aparte le pasa la lista a la funcion "liberaraux" la cual se encarga de
; ;hacer la recursion simple y encontrar el planeta con menor porcentaje
; ;
; ;lista: Lista con los planetas y sus porcentajes de liberacion. 
(define (liberar lista)
  (set! menor 120)
  (liberaraux lista))

; ;Funcion auxiliar de liberar que se encarga de encontrar el planeta con el menor porcentaje, para ello
; ;recibe la lista de pares de los planetas y verifica 3 casos, cuando la lista esta vacia(devolviendo una lista vacia)
; ;cuando la lista solo tiene un par(devuelve el nombre del planeta) y cuando la lista tiene mas de 1 elemento, en este
; ;ultimo caso se utiliza recursion simple para recorrer la lista, luego se hace uso de un if que sirve para encontrar el porcentaje
; ;de menor valor, una vez obtenido el menor porcentaje se procede a otro if en el que se compara el porcentaje del planeta actual
; ;con el que de momento tiene el menor valor, si el planeta actual tiene un menor procentaje entonces lis toma el nombre de
; ;el planeta actual, en caso contrario se queda con el nombre del planeta que ya se tenia
; ;
; ;lista: Corresponde a la lista de los planetas junto con su porcentaje
(define (liberaraux lista)
  (cond
     ((null? lista) '())

     ((null? (cdr lista)) (list (car (car lista))))

     (else
       (let ((lis (liberaraux (cdr lista))))

         (if (< menor (car (cdr (cadr lista))))               
             (set! menor menor)               
             (set! menor (car (cdr (cadr lista))))               
           )

         (if (< (cadar lista) menor)
             (list (car (car lista)))
              lis
          )
        )
      )
   )
)


