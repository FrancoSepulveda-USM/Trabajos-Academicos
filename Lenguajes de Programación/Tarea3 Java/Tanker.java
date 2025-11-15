public class Tanker extends Enemigo{
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase Tanker utilizando el constructor de su clase
    padre, Enemigo.
    */
    public Tanker(){
        super(210, 10, 1f, 0.85f, 0.70f);
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: char.
    *
    Retorna el caracter que representara a la clase Tanker.
    */
    @Override
    public char getRepresentacion(){
        return 'K'; 
    }
}
