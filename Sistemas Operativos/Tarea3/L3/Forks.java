package L3;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.ForkJoinPool;
import java.util.concurrent.Future;
import java.util.concurrent.RecursiveTask;

public class Forks extends RecursiveTask<Character>{
    private Character Cero = '0';
    private int inicio_fila;
    private int inicio_col;
    private int final_fila;
    private int final_col;
    private Matriz matriz;
    private static AtomicBoolean esta = new AtomicBoolean(false);//Variable booleana que indica si ya se encontró la letra o no.
    private static volatile Character letraEncontrada = '0';//COMPARTIDA

/*Constructor
**
*Entrada: inicio_fila (int) -> Variable que representa el numero la fila de inicio de la matriz.
*         inicio_col (int) -> Variable que representa el numero de la primera columna de la matriz.
*         final_fila (int) -> Variable que representa el numero de la ultima fila de la matriz.
*         final_col (int) -> Variable que representa el numero de la ultima columna de la matriz.
*         matriz (Matriz) -> Matriz con la que trabajaran los forks(variable compartida).
**
*Explicacion: Inicializa la clase Forks asignandole la matriz con la que trabajara y 
*define las dimensiones de la misma, aparte inicia la variable "esta" como falsa.
**
*Salida: No tiene
**
*/
    public Forks(int inicio_fila, int inicio_col, int final_fila, int final_col, Matriz matriz){
        this.final_col =final_col;
        this.final_fila = final_fila;
        this.inicio_col = inicio_col;
        this.inicio_fila = inicio_fila;
        this.matriz = matriz;
        esta.set(false);
    }


/*Método de forkjoin
**
*Entrada: No tiene.
**
*Explicacion: Función encargada de dividir en 4 cuadrantes la matriz mediante recursión, asignandole cada cuadrante a un fork. 
*La matriz se sigue dividiendo recursivamente hasta que esta sea los suficientemente pequeña (4x4 o menos), en ese caso se 
*procede a buscar la letra directamente. Una vez la letra sea encontrada por alguno de los procesos, se establece "esta" como true
*generando que los demás forks no sigan con la recursión y retornen Cero. 
**
*Salida: Retorna la letra encontrada en la matriz (en caso de que haya). En caso contrario, retorna '0'.
**
*/
    @Override
    public Character compute(){
        //Se encontró la letra, que no sigan los procesos
        if(esta.get()){
            return Cero;
        }


        if(final_fila-inicio_fila <=4 && final_col-inicio_col<=4){
            Character letra = this.matriz.recorrerMatriz(inicio_fila, final_fila, inicio_col, final_col);
            if(letra!='0'){//Se encontró la letra
                this.letraEncontrada = letra;
                esta.set(true);
                return letra;
            }
            return Cero;
        }

        int mitadFila = (final_fila-inicio_fila)/2;
        int mitadCol = (final_col-inicio_col)/2;
        //Threads threadC1 = new Threads(inicio_fila, inicio_col, inicio_fila+mitadFila, inicio_col+mitadCol, matriz);
        Forks proceso1 = new Forks(inicio_fila, inicio_col, inicio_fila+mitadFila, inicio_col+mitadCol, matriz);
        //Threads threadC2 = new Threads(inicio_fila, inicio_col+mitadCol, inicio_fila+mitadFila, final_col, matriz);
        Forks proceso2 = new Forks(inicio_fila, inicio_col+mitadCol, inicio_fila+mitadFila, final_col, matriz);
        //Threads threadC3 = new Threads(inicio_fila+mitadFila, inicio_col, final_fila, inicio_col+mitadCol, matriz);
        Forks proceso3 = new Forks(inicio_fila+mitadFila, inicio_col, final_fila, inicio_col+mitadCol, matriz);
        //Threads threadC4 = new Threads(inicio_fila+mitadFila, inicio_col+mitadCol, final_fila, final_col, matriz);
        Forks proceso4 = new Forks(inicio_fila+mitadFila, inicio_col+mitadCol, final_fila, final_col, matriz);

        //threadC1.start();
        proceso1.fork();
        //threadC2.start();
        proceso2.fork();
        //threadC3.start();
        proceso3.fork();
        //threadC4.start();
        proceso4.fork();

        char[] resultado = new char[4];
        resultado[0] = proceso1.join();
        resultado[1] = proceso2.join();
        resultado[2] = proceso3.join();
        resultado[3] = proceso4.join();
        for(int i =0; i<4;i++){
            if(resultado[i] != '0'){
                this.letraEncontrada = resultado[i];
                return resultado[i];
            }
        }
        return Cero;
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

/*muestraMatriz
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

/*set_esta()
**
*Entrada: No tiene.
**
*Explicacion: Establece el atributo "esta" como false. 
**
*Salida: No tiene..
**
*/
    public void set_esta(){
        esta.set(false);
    }
}