public abstract class Arma {
    private int dano;
    private float precision;

    /*
    Parametro dano: int.
    Parametro prec: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos dano y precision con los valores pasados por parametro.
    */
    public Arma(int dano, float prec){
        this.dano = dano;
        this.precision = prec;
    }

    /*
    Parametro prob_hit: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Funcion que usaran las subclases de Arma para calcular el dano de cada arma.
    */
    public abstract int calcularDano(float prob_hit);

    /*
    Parametro danio: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo dano el valor pasado por parametro.
    */
    public void setDano(int danio){
        this.dano=danio;
    }

    /*
    Parametro prec: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo precision el valor pasado por parametro.
    */
    public void setPrecision(float prec){
        precision = prec;
    }

    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna el valor del atributo dano.
    */
    public int getDano(){
        return this.dano;
    }

    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: float.
    *
    Retorna el valor del atributo precision.
    */
    public float getPrecision(){
        return this.precision;
    }
}
