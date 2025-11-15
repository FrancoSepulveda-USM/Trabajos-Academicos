package L3;
import java.util.concurrent.Semaphore;
import java.util.concurrent.atomic.AtomicBoolean;

public class Threads extends Thread{
    private int inicio_fila;
    private int inicio_col;
    private int final_fila;
    private int final_col;
    private Matriz matriz;
    private static AtomicBoolean esta = new AtomicBoolean(false);
    private static volatile Character letraEncontrada = '0';//COMPARTIDA

/*Constructor
**
*Entrada: inicio_fila (int) -> Variable que representa el numero la fila de inicio de la matriz.
*         inicio_col (int) -> Variable que representa el numero de la primera columna de la matriz.
*         final_fila (int) -> Variable que representa el numero de la ultima fila de la matriz.
*         final_col (int) -> Variable que representa el numero de la ultima columna de la matriz.
*         matriz (Matriz) -> Matriz con la que trabajaran los forks(variable compartida).
**
*Explicacion: Inicializa la clase Threads asignandole la matriz con la que trabajara(campo matriz) y 
*define las dimensiones de la misma, aparte inicia la variable "esta" como falsa.
**
*Salida: No tiene
**
*/
    public Threads(int inicio_fila, int inicio_col, int final_fila, int final_col, Matriz matriz){
        this.final_col =final_col;
        this.final_fila = final_fila;
        this.inicio_col = inicio_col;
        this.inicio_fila = inicio_fila;
        this.matriz = matriz;
        esta.set(false);
    }


/*Método de threads
**
*Entrada: No tiene.
**
*Explicacion: Función encargada de dividir en 4 cuadrantes la matriz mediante recursión, asignandole cada cuadrante a una hebra. 
*La matriz se sigue dividiendo recursivamente hasta que esta sea los suficientemente pequeña (4x4 o menos), en ese caso se 
*procede a buscar la letra directamente. Una vez la letra sea encontrada por alguna de las hebras, se guarda en el campo "letraEncontrada" y
*y establece el atributo "esta" como true generando que las demás hebras no sigan con la recursión y retornen. 
**
*Salida: No tiene.
**
*/
    @Override
    public void run(){
        //Se encontró la letra, que no sigan las hebras
        if(esta.get()){
            return;
        }

        //Caso base en donde la matriz es lo suficientemente pequeña
        if(final_fila-inicio_fila <=4 && final_col-inicio_col<=4){
            //Recorro la matriz
            Character letra = this.matriz.recorrerMatriz(inicio_fila, final_fila, inicio_col, final_col);
            if(letra!='0'){//Se encontró la letra
                letraEncontrada = letra;
                esta.set(true);
            }
            return;
        }

        //4 threads recursivos que recorren la matriz por cuadrantes
        int mitadFila = (final_fila-inicio_fila)/2;
        int mitadCol = (final_col-inicio_col)/2;
        Threads threadC1 = new Threads(inicio_fila, inicio_col, inicio_fila+mitadFila, inicio_col+mitadCol, matriz);
        Threads threadC2 = new Threads(inicio_fila, inicio_col+mitadCol, inicio_fila+mitadFila, final_col, matriz);
        Threads threadC3 = new Threads(inicio_fila+mitadFila, inicio_col, final_fila, inicio_col+mitadCol, matriz);
        Threads threadC4 = new Threads(inicio_fila+mitadFila, inicio_col+mitadCol, final_fila, final_col, matriz);
        
        threadC1.start();
        threadC2.start();
        threadC3.start();
        threadC4.start();
        try{
            threadC1.join();
            threadC2.join();
            threadC3.join();
            threadC4.join();
        //}
    }   catch (InterruptedException e){
        System.out.println("Se ha interrumpido el hilo.");
        Thread.currentThread().interrupt();
        }   
    }

/*get_letra()
**
*Entrada: No tiene.
**
*Explicacion: Función que retorna el valor del atributo letraEncontrada, que será la letra si es que se encontro alguna en la matriz,
*'0' en caso de que no se haya encontrado ninguna. Aparte establece el campo 'esta' como false para no provocar errores en el flujo de
*ejecución del método run. Si no se estableciera como false, entonces en el método run entraria siempre al if(esta.get()) por lo que 
*no recorreria la matriz recursivamente.  
**
*Salida: Retorna la letra encontrada en la matriz, si es que había letra en la matriz, en caso de que la matriz no tenga letra
*retorna '0'.
**
*/
    public char get_letra(){
        esta.set(false);
        return letraEncontrada;
    }

/*get_matriz()
**
*Entrada: No tiene.
**
*Explicacion: Retorna la matriz asociada a la clase Forks.  
**
*Salida: Matriz asociada al atributo "matriz" de la clase Forks.
**
*/
    public Matriz get_matriz(){
        return this.matriz;
    }

/*muestraMatriz()
**
*Entrada: No tiene.
**
*Explicacion: Muestra la matriz asociada a la clase Forks. 
**
*Salida: No tiene.
**
*/
    public void muestraMatriz(){
        Matriz matriz = this.get_matriz();
        matriz.mostrarMatriz();
    }
}
