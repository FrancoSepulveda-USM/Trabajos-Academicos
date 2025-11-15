package L3;
import java.io.IOException;
import java.io.FileWriter;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.text.DecimalFormat;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.ForkJoinPool;
import java.util.concurrent.Future;
import java.util.concurrent.RecursiveTask;

public class Main {
    static char[] palabra = new char[12];
    static String nom_capeta = "Caso1";
    static int tiempo_total = 0;

/*main
**
*Entrada: args (String) ->Recibe 0 o 1 como argumento, donde 0 indica que se ejecuta el proceso de forks y 1 el proceso con hebras.
**
*Explicacion: Función principal que utiliza las clases "Forks", "Threads" y "Matriz" para encontrar de forma recursiva una letra en matrices 
*de dimensiones que van desde 4x4 hasta 32x32, las matrices se leen de archivos que se encuentran en la ruta L3/Casoi/codej(i es un numero que depende del 
*caso de prueba, se dejo i=1 como predeterminado, mientras que j va desde 1 hasta la cantidad de archivos code(cantidad de matrices) que habrá). 
*Por cada matriz leida se encuentra la letra ubicada en ella y se mide el tiempo que demora en encontrar esa letra, ambas cosas se muestran por terminal. 
*Una vez se recorren todas las matrices, se muestra por terminal la palabra conformada por las letras encontradas y el tiempo total que demoro.
*Ademas, en archivos .txt("ThreadsResults.txt" cuando se utilizan threads y "ForksResults.txt" cuando se usan forks) se escribe la palabra y 
*el tiempo tanto en ms como en ns que demoro el programa en encontrarla.  
**
*Salida: No tiene.
**
*/
    public static void main(String []args){
        if(args.length == 0 || (Integer.parseInt(args[0]) != 0 && Integer.parseInt(args[0]) !=1)){
            System.out.println("Argumento mal pasado");
            return;
        }
        int cant_code = 0;
        String dir = "L3/"+nom_capeta;
        Path path = Paths.get(dir);

        try {             //Contar cantidad de elementos dentro de Casos
            cant_code = (int) Files.list(path).filter(Files::isRegularFile).count();                      
        } catch (IOException interrupcion) {
            interrupcion.printStackTrace();  
        }

        int flag = Integer.parseInt(args[0]);
        if(flag == 0){     //EJECUCION CON FORKS
            System.out.println("\nEJECUCION CON FORKS");
            System.out.println("Cantidad de archivos: " + cant_code);
            long Tiempo_inicial = System.currentTimeMillis();
            long Tiempo_inicial_nano = System.nanoTime();
            for (int i = 1; i <= cant_code; i++) {
                long Tiempo_ejecucion = System.nanoTime();//Tiempo de busqueda de cada letra
                
                String nombreArchivo = "L3/"+nom_capeta+"/code" + i; //Asumiendo que los archivos se llaman "code1", "code2", etc.
                Matriz matriz = new Matriz(nombreArchivo);

                System.out.println("Matriz leida de la ruta " + nombreArchivo);

                ForkJoinPool FJP = new ForkJoinPool();
                Forks Proceso = new Forks(0, 0, matriz.get_fila(), matriz.get_columna(), matriz);
                Character resultado = FJP.invoke(Proceso);

                long Tiempo_ejecucion_final = System.nanoTime()-Tiempo_ejecucion;//Tiempo de busqueda de cada letra
                
                palabra[i-1] =  resultado;
                System.out.println("Letra: "+resultado+" Tiempo[ns]: "+Tiempo_ejecucion_final);//Imprimo la letra con el tiempo que tomó.
            }
            long Tiempo_final = System.currentTimeMillis()-Tiempo_inicial;
            long Tiempo_final_nano =System.nanoTime()-Tiempo_inicial_nano;
            System.out.println("Palabra final: "+String.valueOf(palabra)+" Tiempo_total[ns]: "+Tiempo_final_nano);//Imprimo la palabracon el tiempo total
            
            String ruta = "L3/ForksResults.txt";
            
            try(FileWriter escribir = new FileWriter(ruta)){
                escribir.write("Resultado SOLO Forks\n");
                escribir.write("Palabra: "+ String.valueOf(palabra)+"\n");
                escribir.write("Tiempo[ms]: "+ String.valueOf(Tiempo_final)+"\n");
                escribir.write("Tiempo[ns]: "+ String.valueOf(Tiempo_final_nano)+"\n");
            }catch(IOException interrupcion){
                System.out.println("Error escribiendo el resultado de Forks");
                interrupcion.printStackTrace();

            }
        }else{             //EJECUCION CON THREADS
            System.out.println("\nEJECUCION CON THREADS");
            System.out.println("Cantidad de archivos: " + cant_code);
            long Tiempo_inicial = System.currentTimeMillis();
            long Tiempo_inicial_nano = System.nanoTime();
            for (int i = 1; i <= cant_code; i++) {
                long Tiempo_ejecucion = System.nanoTime();//Tiempo de busqueda de cada letra
                String nombreArchivo = "L3/"+nom_capeta+"/code" + i; // Asumiendo que los archivos se llaman "code1", "code2", etc.
                Matriz matriz = new Matriz(nombreArchivo);
                System.out.println("Matriz leida de la ruta " + nombreArchivo);
                
                
                Threads thread = new Threads(0, 0, matriz.get_fila(), matriz.get_columna(), matriz); 
                
                thread.start();
                try{
                    thread.join();
                    
                } catch(InterruptedException e){
                    System.out.println("El hilo fue interrumpido.");
                    Thread.currentThread().interrupt();
                }

                long Tiempo_ejecucion_final = System.nanoTime()-Tiempo_ejecucion;//Tiempo de busqueda de cada letra
                
                palabra[i-1] = thread.get_letra();
                
                System.out.println("Letra: "+thread.get_letra()+" Tiempo[ns]: "+Tiempo_ejecucion_final);//Imprimo la letra con el tiempo que tomó.
            }
            long Tiempo_final = System.currentTimeMillis()-Tiempo_inicial;
            long Tiempo_final_nano =System.nanoTime()-Tiempo_inicial_nano;
            System.out.println("Palabra final: "+String.valueOf(palabra)+" Tiempo_total[ns]: "+Tiempo_final_nano);//Imprimo la palabra con el tiempo total
            
            String ruta = "L3/ThreadsResults.txt";
            
            try(FileWriter escribir = new FileWriter(ruta)){
                escribir.write("Resultado SOLO Threads\n");
                escribir.write("Palabra: "+ String.valueOf(palabra)+"\n");
                escribir.write("Tiempo[ms]: "+ String.valueOf(Tiempo_final)+"\n");
                escribir.write("Tiempo[ns]: "+ String.valueOf(Tiempo_final_nano)+"\n");
            }catch(IOException interrupcion){
                System.out.println("Error escribiendo el resultado de Threads");
                interrupcion.printStackTrace();

            }
            
        }
        System.out.println("");
        return;
    }
}
