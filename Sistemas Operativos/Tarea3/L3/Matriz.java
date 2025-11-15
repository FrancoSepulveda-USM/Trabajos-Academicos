package L3;
import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;

public class Matriz {
    private char[][] matriz;
    private int fila;
    private int col;
    
/*Constructor
**
*Entrada: nombreArchivo (String) ->Nombre del archivo del cual se leera la matriz.
**
*Explicacion: Lee la matriz proveniente del archivo y la guarda en el atributo matriz, guarda en el campo "fila" y "col" la
*cantidad de filas y columnas de la matriz. 
**
*Salida: No tiene.
**
*/
    public Matriz(String nombreArchivo){
        try (BufferedReader br = new BufferedReader(new FileReader(nombreArchivo))) {
            // Lectura del fichero
            String primeraLinea = br.readLine().replace("x"," ");
            String[] n_m = primeraLinea.split(" ");
            int n = Integer.parseInt(n_m[0]), m=Integer.parseInt(n_m[1]);
            this.fila = n;
            this.col = m;
            this.matriz = new char[n][m];
            for(int i=0;i<n;i++){
                String linea = br.readLine();
                String[] car = linea.split(" ");
                for(int j=0;j<m;j++){
                    matriz[i][j] = car[j].charAt(0);
                }
            }
        }
        catch(Exception e){
            e.printStackTrace();
        }
    }

/*get_fila()
**
*Entrada: No tiene
**
*Explicacion: Retorna la cantidad de filas que tiene la matriz. 
**
*Salida: Cantidad de filas de la matriz.
**
*/
    public int get_fila(){
        return this.fila;
    }

/*get_columna()
**
*Entrada: No tiene
**
*Explicacion: Retorna la cantidad de columnas que tiene la matriz. 
**
*Salida: Cantidad de columnas de la matriz.
**
*/
    public int get_columna(){
        return this.col;
    }

/*mostrarMatriz()
**
*Entrada: No tiene.
**
*Explicacion: Muestra la matriz. 
**
*Salida: No tiene.
**
*/
    public void mostrarMatriz(){
        for(int i=0;i<matriz.length;i++){
            for(int j=0;j<matriz[i].length;j++){
                System.out.print(matriz[i][j]+" ");
            }
            System.out.println();
        }
    }

/*recorrerMatriz()
**
*Entrada: inicio_fila (int) -> Variable que representa el numero de la fila de inicio de la matriz.
*         inicio_col (int) -> Variable que representa el numero de la primera columna de la matriz.
*         final_fila (int) -> Variable que representa el numero de la ultima fila de la matriz.
*         final_col (int) -> Variable que representa el numero de la ultima columna de la matriz.
**
*Explicacion: Recorre buscando la letra, si la encuentra la retorna, caso contrario retorn '0'. 
**
*Salida: Retorna la letra en caso de encontrarla, '0' en caso contrario.
**
*/
    public char recorrerMatriz(int inicio_fila,int final_fila,int inicio_col,int final_col){
        for(int i=inicio_fila;i<final_fila;i++){
            for(int j=inicio_col;j<final_col;j++){
                if(this.matriz[i][j]!='0'){
                    return this.matriz[i][j];
                }
            }
        }
        return '0';
    }
}
