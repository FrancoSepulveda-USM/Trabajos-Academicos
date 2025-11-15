public class Runner extends Enemigo{
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase Runner utilizando el constructor de su clase
    padre, Enemigo.
    */
    public Runner(){
        super(140, 15, 0.85f, 0.75f, 0.6f);
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: char.
    *
    Retorna el caracter que representara a la clase Runner.
    */
    @Override
    public char getRepresentacion(){
        return 'R'; 
    }
}
