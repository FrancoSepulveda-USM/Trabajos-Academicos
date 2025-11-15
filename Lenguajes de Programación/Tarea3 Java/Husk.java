public class Husk extends Enemigo{
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase Husk utilizando el constructor de su clase
    padre, Enemigo.
    */
    public Husk(){
        super(70, 20, 0.65f, 0.6f, 0.45f);
    }

    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: char.
    *
    Retorna el caracter que representara a la clase Husk.
    */
    @Override
    public char getRepresentacion(){
        return 'H'; 
    }
}
